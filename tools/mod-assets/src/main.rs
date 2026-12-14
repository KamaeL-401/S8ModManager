mod texture;

use serde_json::{Value, json};
use std::io::Write;
use std::{env, error::Error, fs, io, path::Path, process::Command};

type Result<T> = std::result::Result<T, Box<dyn Error>>;

fn invalid(message: &str) -> Box<dyn Error> {
    io::Error::new(io::ErrorKind::InvalidData, message).into()
}

fn word(output: &mut Vec<u8>, value: u32) {
    output.extend(value.to_le_bytes());
}

fn encode(path: &str, loop_start: u32) -> Result<(Vec<u8>, u32)> {
    let mut ogg = if path.ends_with(".g1l") {
        let input = fs::read(path)?;
        let start = input
            .windows(4)
            .position(|x| x == b"KOVS")
            .ok_or_else(|| invalid("곡 머리가 없습니다."))?;
        let size = u32::from_le_bytes(
            input
                .get(start + 4..start + 8)
                .ok_or_else(|| invalid("곡 크기가 없습니다."))?
                .try_into()?,
        ) as usize;
        let mut data = input
            .get(start + 32..start + 32 + size)
            .ok_or_else(|| invalid("곡 자료가 잘렸습니다."))?
            .to_vec();
        for (i, byte) in data.iter_mut().take(256).enumerate() {
            *byte ^= i as u8;
        }
        data
    } else {
        let output = Command::new("ffmpeg")
            .args([
                "-nostdin",
                "-v",
                "error",
                "-i",
                path,
                "-c:a",
                "libvorbis",
                "-q:a",
                "6",
                "-ar",
                "48000",
                "-ac",
                "2",
                "-f",
                "ogg",
                "pipe:1",
            ])
            .output()?;
        if !output.status.success() {
            return Err(invalid(&String::from_utf8_lossy(&output.stderr)));
        }
        output.stdout
    };
    let mut pages = ogg.as_slice();
    let mut samples = 0;
    while !pages.is_empty() {
        if pages.len() < 27 || &pages[..4] != b"OggS" {
            return Err(invalid("곡 페이지가 잘못되었습니다."));
        }
        let segments = 27 + usize::from(pages[26]);
        let sizes = pages
            .get(27..segments)
            .ok_or_else(|| invalid("곡 페이지가 잘렸습니다."))?;
        let payload = sizes.iter().map(|&size| usize::from(size)).sum::<usize>();
        if pages[5] & 4 != 0 {
            samples = u32::try_from(i64::from_le_bytes(pages[6..14].try_into()?))?;
        }
        pages = pages
            .get(segments + payload..)
            .ok_or_else(|| invalid("곡 본문이 잘렸습니다."))?;
    }
    if samples == 0 || (loop_start != u32::MAX && loop_start >= samples) {
        return Err(invalid("곡 길이 또는 반복 시작점이 잘못되었습니다."));
    }
    let mut data = b"KOVS".to_vec();
    word(&mut data, u32::try_from(ogg.len())?);
    word(
        &mut data,
        if loop_start == u32::MAX {
            0
        } else {
            loop_start
        },
    );
    word(&mut data, 3);
    word(&mut data, u32::from(loop_start == u32::MAX));
    data.resize(32, 0);
    for (i, byte) in ogg.iter_mut().take(256).enumerate() {
        *byte ^= i as u8;
    }
    data.extend(ogg);
    Ok((data, samples))
}

fn relative_path(path: &str) -> Result<()> {
    if path.is_empty()
        || path.contains([':', '\\'])
        || path
            .split('/')
            .any(|p| matches!(p, "" | "." | "..") || p.ends_with(['.', ' ']))
    {
        return Err(invalid("경로는 슬래시로 구분한 상대 경로여야 합니다."));
    }
    Ok(())
}

fn game_files(doc: &mut Value) -> Result<&mut Vec<Value>> {
    let object = doc
        .as_object_mut()
        .ok_or_else(|| invalid("모드 설정은 객체여야 합니다."))?;
    object
        .entry("gameFiles")
        .or_insert(json!([]))
        .as_array_mut()
        .ok_or_else(|| invalid("게임 파일 설정은 목록이어야 합니다."))
}

fn save_manifest(path: &Path, doc: &Value) -> Result<()> {
    let mut file = tempfile::NamedTempFile::new_in(path.parent().unwrap().join("."))?;
    serde_json::to_writer_pretty(&mut file, doc)?;
    writeln!(file)?;
    file.persist(path)?;
    Ok(())
}

fn register(
    manifest: &Path,
    target: &str,
    mode: &str,
    source: &str,
    extra: Option<&str>,
) -> Result<()> {
    for path in [
        Some(target),
        Some(source),
        (mode == "records").then_some(extra).flatten(),
    ]
    .into_iter()
    .flatten()
    {
        relative_path(path)?;
    }
    let root = manifest
        .parent()
        .ok_or_else(|| invalid("설정 경로가 잘못되었습니다."))?;
    if !root.join(source).is_file() {
        return Err(invalid("모드 자료 파일이 없습니다."));
    }
    let mut doc: Value = serde_json::from_slice(&fs::read(manifest)?)?;
    let files = game_files(&mut doc)?;
    let entry = match mode {
        "append" => {
            json!({"target":target,"append":source,"size":extra.ok_or_else(||invalid("원본 크기가 필요합니다."))?.parse::<u64>()?})
        }
        "records" => match extra {
            Some(index) => json!({"target":target,"records":source,"index":index}),
            None => json!({"target":target,"records":source}),
        },
        "replace" => {
            let hash = extra
                .filter(|s| {
                    s.len() == 32
                        && s.bytes()
                            .all(|b| b.is_ascii_digit() || (b'a'..=b'f').contains(&b))
                })
                .ok_or_else(|| invalid("원본 해시는 소문자 열여섯진수 서른두 자리여야 합니다."))?;
            json!({"target":target,"replace":source,"md5":hash})
        }
        _ => return Err(invalid("등록 방식을 확인하십시오.")),
    };
    if let Some(existing) = files.iter().find(|x| {
        x["target"]
            .as_str()
            .is_some_and(|p| p.eq_ignore_ascii_case(target))
    }) {
        if *existing == entry {
            return Ok(());
        }
        return Err(invalid("같은 게임 파일의 등록이 이미 있습니다."));
    } else {
        files.push(entry);
    }
    save_manifest(manifest, &doc)
}

fn main() -> Result<()> {
    let args: Vec<_> = env::args().skip(1).collect();
    match args.as_slice() {
        [command, input, manifest, name, atlas_key, sprite_key] if command == "png-pack" => {
            texture::pack(
                input,
                Path::new(manifest),
                name,
                u32::from_str_radix(atlas_key, 16)?,
                u32::from_str_radix(sprite_key, 16)?,
            )
        }
        [command, input, manifest, key] if command == "bg-pack" => {
            texture::pack_background(input, Path::new(manifest), u32::from_str_radix(key, 16)?)
        }
        [command, format, input, output] if command == "bc-raw" => {
            texture::bc_raw(format, input, Path::new(output))
        }
        [mode, output, paths @ ..]
            if mode == "audio" && !paths.is_empty() && paths.len() % 2 == 0 =>
        {
            let count = paths.len() / 2;
            let mut data = b"S8TM".to_vec();
            word(&mut data, u32::try_from(count)?);
            data.resize((8 + count * 16).next_multiple_of(16), 0);
            for (i, pair) in paths.chunks_exact(2).enumerate() {
                let loop_start = if pair[1] == "-" {
                    u32::MAX
                } else {
                    pair[1].parse()?
                };
                let (track, samples) = encode(&pair[0], loop_start)?;
                data.resize(data.len().next_multiple_of(16), 0);
                let offset = u32::try_from(data.len())?;
                let start = 8 + i * 16;
                for (j, value) in [offset, u32::try_from(track.len())?, samples, loop_start]
                    .into_iter()
                    .enumerate()
                {
                    data[start + j * 4..start + j * 4 + 4].copy_from_slice(&value.to_le_bytes());
                }
                data.extend(track);
            }
            fs::write(output, data)?;
            Ok(())
        }
        [command, manifest, mode, target, source, rest @ ..]
            if command == "register" && rest.len() <= 1 =>
        {
            register(
                Path::new(manifest),
                target,
                mode,
                source,
                rest.first().map(String::as_str),
            )
        }
        _ => Err(invalid("사용법은 README.md를 참조하십시오.")),
    }
}
