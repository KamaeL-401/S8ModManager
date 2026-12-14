use crate::{Result, invalid, word};
use serde_json::{Value, json};
use std::io::Write;
use std::{fs, path::Path};

// 그림을 덧붙일 게임 꾸러미: 경로, 게임 원래 크기, 색인 자리 표시의 파일 번호.
struct Archive {
    target: &'static str,
    size: u64,
    file_id: u16,
}

// 화면 부품 꾸러미.
const UI: Archive = Archive { target: "0002/0x01e1e380.fdata", size: 84_442_447, file_id: 8 };
// 사건 배경 꾸러미. 배경은 여기 있어야 불린다(화면 부품 꾸러미에 두면 게임이 멈춤, 12-11).
// 계절 모드도 덧붙이므로 매니저의 공유 덧붙이기(sharedFileId)로 등록한다.
const BACKGROUNDS: Archive = Archive { target: "0002/0x98561b5c.fdata", size: 74_431_859, file_id: 0x300 };
const INDEX: &str = "0002/root.rdb";

fn number(bytes: &[u8], at: usize) -> u32 {
    u32::from_le_bytes(bytes[at..at + 4].try_into().unwrap())
}

fn put(bytes: &mut [u8], at: usize, value: u32) {
    bytes[at..at + 4].copy_from_slice(&value.to_le_bytes());
}

fn read_png(input: &str) -> Result<image::RgbaImage> {
    Ok(image::ImageReader::with_format(
        std::io::BufReader::new(fs::File::open(input)?),
        image::ImageFormat::Png,
    )
    .decode()?
    .into_rgba8())
}

// flags: 화면 부품은 0x0800000a, 사건 배경은 게임 배경·계절 그림과 같은 0x0000000a.
fn texture(image: &image::RgbaImage, flags: u32) -> Result<Vec<u8>> {
    let (width, height) = image.dimensions();
    if !(4..=2048).contains(&width)
        || !(4..=2048).contains(&height)
        || !width.is_power_of_two()
        || !height.is_power_of_two()
    {
        return Err(invalid(
            "가로와 세로는 각각 4에서 2048 사이의 2의 거듭제곱이어야 합니다.",
        ));
    }
    let format = texpresso::Format::Bc3;
    let mut pixels = vec![0; format.compressed_size(width as usize, height as usize)];
    format.compress(
        image.as_raw(),
        width as usize,
        height as usize,
        Default::default(),
        &mut pixels,
    );

    let mut data = b"GT1G0600".to_vec();
    for value in [56 + pixels.len() as u32, 32, 1, flags, 0, 0, 4] {
        word(&mut data, value);
    }
    data.extend([
        0x10,
        0x5b,
        (height.ilog2() * 16 + width.ilog2()) as u8,
        0,
        0x11,
        0x10,
        0x21,
        0x10,
    ]);
    data.extend([12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1]);
    data.extend(pixels);
    Ok(data)
}

// 압축만 한 픽셀 자료(머리말 없음). 얼굴 추가 칸(EDIT_KAO) 그림처럼 머리말을 따로 붙이는 곳에 쓴다.
pub fn bc_raw(format: &str, input: &str, output: &Path) -> Result<()> {
    let format = match format {
        "bc1" => texpresso::Format::Bc1,
        "bc3" => texpresso::Format::Bc3,
        _ => return Err(invalid("형식은 bc1 또는 bc3 이어야 합니다.")),
    };
    let image = image::ImageReader::with_format(
        std::io::BufReader::new(fs::File::open(input)?),
        image::ImageFormat::Png,
    )
    .decode()?
    .into_rgba8();
    let (width, height) = image.dimensions();
    if width % 4 != 0 || height % 4 != 0 {
        return Err(invalid("가로와 세로는 4의 배수여야 합니다."));
    }
    let mut pixels = vec![0; format.compressed_size(width as usize, height as usize)];
    format.compress(image.as_raw(), width as usize, height as usize, Default::default(), &mut pixels);
    fs::write(output, pixels)?;
    Ok(())
}

// IDRK resource attributes and locator for the game's common UI archive.
pub fn pack(
    input: &str,
    manifest: &Path,
    name: &str,
    atlas_key: u32,
    sprite_key: u32,
) -> Result<()> {
    if name.is_empty()
        || name.len() >= 64
        || !name.bytes().all(|b| b.is_ascii_alphanumeric() || b == b'_')
        || atlas_key == 0
        || sprite_key == 0
        || atlas_key == sprite_key
    {
        return Err(invalid("그림 이름 또는 자원 키가 잘못되었습니다."));
    }
    let atlas = texture(&read_png(input)?, 0x0800000a)?;
    let mut sprite = vec![0; 108];
    put(&mut sprite, 0, 1);
    sprite[4..4 + name.len()].copy_from_slice(name.as_bytes());
    for at in [80, 92, 96, 100] {
        put(&mut sprite, at, 1_f32.to_bits());
    }
    put(&mut sprite, 104, 1);
    add_records(
        manifest,
        &UI,
        vec![
            (atlas_key, 0xafbec60c, 8, &ATLAS_ATTRIBUTES[..], atlas),
            (sprite_key, 0xf20de437, 0, &[0xdbe36edc, 0][..], sprite),
        ],
    )
}

const ATLAS_ATTRIBUTES: [u32; 10] = [
    0x5e64a006, 2, 5, 1, 0xd69d6c64, 5, 1, 0x0fda9260, 0, 0x00100000,
];

// 사건 배경 그림 하나를 key 로 붙인다.
// 키는 게임 색인에 없는 값이어야 한다(번호 셈식 키는 100 번부터 게임 자원과 겹친다).
pub fn pack_background(input: &str, manifest: &Path, key: u32) -> Result<()> {
    if key == 0 {
        return Err(invalid("자원 키가 잘못되었습니다."));
    }
    // 게임은 2048x2048 판의 왼쪽 위 1920x1080 만 그린다. 늘리지 않고 그 자리에 놓는다.
    let picture = read_png(input)?;
    if picture.width() > 2048 || picture.height() > 2048 {
        return Err(invalid("배경 그림은 2048x2048 보다 클 수 없습니다."));
    }
    let mut image = image::RgbaImage::from_pixel(2048, 2048, image::Rgba([0, 0, 0, 255]));
    image::imageops::replace(&mut image, &picture, 0, 0);
    add_records(
        manifest,
        &BACKGROUNDS,
        vec![(key, 0xafbec60c, 8, &ATLAS_ATTRIBUTES[..], texture(&image, 0x0000000a)?)],
    )
}

type Record<'a> = (u32, u32, u32, &'a [u32], Vec<u8>);

fn add_records(manifest: &Path, dest: &Archive, records: Vec<Record>) -> Result<()> {
    let keys: Vec<u32> = records.iter().map(|r| r.0).collect();
    let root = manifest.parent().unwrap().join(".");
    let mut doc: Value = serde_json::from_slice(&fs::read(manifest)?)?;
    let files = crate::game_files(&mut doc)?;
    let mut archive = Vec::new();
    let mut index = Vec::new();
    let mut append_entry = None;
    let mut index_entry = None;
    for (i, entry) in files.iter().enumerate() {
        let Some(target) = entry["target"].as_str() else {
            continue;
        };
        if target.eq_ignore_ascii_case(dest.target) {
            let source = entry["append"]
                .as_str()
                .filter(|_| entry["size"].as_u64() == Some(dest.size) && append_entry.is_none())
                .ok_or_else(|| invalid("그림 꾸러미의 기존 등록과 충돌합니다."))?;
            crate::relative_path(source)?;
            archive = fs::read(root.join(source))?;
            append_entry = Some(i);
        }
        if target.eq_ignore_ascii_case(INDEX) {
            let source = entry["records"]
                .as_str()
                .filter(|_| entry.get("index").is_none() && index_entry.is_none())
                .ok_or_else(|| invalid("게임 색인의 기존 등록과 충돌합니다."))?;
            crate::relative_path(source)?;
            index = fs::read(root.join(source))?;
            index_entry = Some(i);
        }
    }

    let mut existing = index.as_slice();
    while !existing.is_empty() {
        if existing.len() < 40 || !existing.starts_with(b"IDRK0000") {
            return Err(invalid("기존 게임 색인 기록이 잘못되었습니다."));
        }
        let length = number(existing, 8) as usize;
        if length < 40 || length.next_multiple_of(4) > existing.len() {
            return Err(invalid("기존 게임 색인 기록의 길이가 잘못되었습니다."));
        }
        if keys.contains(&number(existing, 36)) {
            return Err(invalid("이미 등록된 자원 키입니다."));
        }
        existing = &existing[length.next_multiple_of(4)..];
    }

    for (key, kind, metadata, attributes, data) in records {
        let offset = (dest.size + archive.len() as u64).next_multiple_of(16);
        archive.resize((offset - dest.size) as usize, 0);
        let header_size = 48 + attributes.len() * 4;
        let size = u32::try_from(header_size + data.len())?;
        let mut header = vec![0; header_size];
        header[..8].copy_from_slice(b"IDRK0000");
        for (at, value) in [
            (8, size),
            (16, data.len() as u32),
            (24, data.len() as u32),
            (32, metadata),
            (36, key),
            (40, kind),
        ] {
            put(&mut header, at, value);
        }
        for (i, &value) in attributes.iter().enumerate() {
            put(&mut header, 48 + i * 4, value);
        }
        // 배경 꾸러미의 그림은 꾸러미 쪽 머리의 앞 속성 두 칸이 0 이다(게임 배경·계절 그림과 같게).
        // 색인 쪽은 그대로 둔다. 다르면 배경을 불러올 때 게임이 멈췄다(12-11).
        let mut stored = header.clone();
        if dest.file_id == BACKGROUNDS.file_id {
            stored[48..56].fill(0);
        }
        archive.extend(&stored);
        archive.extend(data);

        if metadata == 0 {
            header[48..].fill(0);
        } else {
            put(&mut header, 48, 0);
        }
        put(&mut header, 8, header_size as u32 + 13);
        put(&mut header, 16, 13);
        header[46] = 2;
        index.extend(header);
        index.extend([1, 4]);
        word(&mut index, u32::try_from(offset)?);
        word(&mut index, size);
        index.extend(dest.file_id.to_le_bytes());
        index.push(0);
        index.resize(index.len().next_multiple_of(4), 0);
    }

    // Publish both new files before switching the manifest. Existing sources remain usable.
    let output = root.join("files");
    fs::create_dir_all(&output)?;
    let mut appended = tempfile::Builder::new()
        .prefix("image-")
        .suffix(".append")
        .tempfile_in(&output)?;
    appended.write_all(&archive)?;
    let mut records = tempfile::Builder::new()
        .prefix("image-")
        .suffix(".records")
        .tempfile_in(&output)?;
    records.write_all(&index)?;
    let append = format!(
        "files/{}",
        appended.path().file_name().unwrap().to_string_lossy()
    );
    let records_path = format!(
        "files/{}",
        records.path().file_name().unwrap().to_string_lossy()
    );
    for (slot, entry) in [
        (
            append_entry,
            if dest.file_id == UI.file_id {
                json!({"target": dest.target, "append": append, "size": dest.size})
            } else {
                json!({"target": dest.target, "append": append, "size": dest.size, "sharedFileId": dest.file_id})
            },
        ),
        (
            index_entry,
            json!({"target": INDEX, "records": records_path}),
        ),
    ] {
        if let Some(i) = slot {
            files[i] = entry;
        } else {
            files.push(entry);
        }
    }
    appended.keep()?;
    records.keep()?;
    crate::save_manifest(manifest, &doc)
}
