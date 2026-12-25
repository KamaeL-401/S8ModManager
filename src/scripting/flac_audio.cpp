#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <wrl/client.h>
#include <cstring>

#pragma comment(lib, "mfuuid.lib")
#pragma comment(lib, "ole32.lib")

namespace {
  using Microsoft::WRL::ComPtr;

  bool read_pcm(const wchar_t *path, BYTE *pcm, DWORD capacity,
                decltype(&MFCreateSourceReaderFromURL) open, decltype(&MFCreateMediaType) create_type) {
    constexpr DWORD audio = MF_SOURCE_READER_FIRST_AUDIO_STREAM;
    ComPtr<IMFSourceReader> reader;
    ComPtr<IMFMediaType> type;
    if (FAILED(open(path, nullptr, &reader)) || FAILED(create_type(&type)) ||
        FAILED(type->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio)) ||
        FAILED(type->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_PCM)) ||
        FAILED(type->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE, 16)) ||
        FAILED(reader->SetCurrentMediaType(audio, nullptr, type.Get())))
      return false;

    ComPtr<IMFMediaType> actual;
    UINT32 rate{}, channels{}, bits{};
    if (FAILED(reader->GetCurrentMediaType(audio, &actual)) ||
        FAILED(actual->GetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND, &rate)) || rate != 48000 ||
        FAILED(actual->GetUINT32(MF_MT_AUDIO_NUM_CHANNELS, &channels)) || channels != 2 ||
        FAILED(actual->GetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE, &bits)) || bits != 16)
      return false;

    DWORD used = 0;
    for (;;) {
      DWORD flags{};
      ComPtr<IMFSample> sample;
      if (FAILED(reader->ReadSample(audio, 0, nullptr, &flags, nullptr, &sample)) ||
          (flags & (MF_SOURCE_READERF_ERROR | MF_SOURCE_READERF_CURRENTMEDIATYPECHANGED)))
        return false;

      if (sample) {
        ComPtr<IMFMediaBuffer> buffer;
        BYTE *data{};
        DWORD count{};
        if (FAILED(sample->ConvertToContiguousBuffer(&buffer)) || FAILED(buffer->Lock(&data, nullptr, &count)))
          return false;

        const bool fits = count <= capacity - used;
        if (fits && count)
          std::memcpy(pcm + used, data, count);
        buffer->Unlock();
        if (!fits)
          return false;

        used += count;
      }

      if (flags & MF_SOURCE_READERF_ENDOFSTREAM)
        return used == capacity;
    }
  }
}

// Optional WAV fallback for a packaged FLAC track. Load Media Foundation only on playback,
// so a Windows installation without the optional media components can still run the mod.
extern "C" __declspec(dllexport) int S8DecodeFlac(const wchar_t *path, BYTE *pcm, DWORD capacity) {
  if (!path || !pcm || !capacity)
    return 0;

  const HRESULT initialized = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
  if (FAILED(initialized) && initialized != RPC_E_CHANGED_MODE)
    return 0;

  HMODULE platform = LoadLibraryExW(L"mfplat.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  HMODULE readers = LoadLibraryExW(L"mfreadwrite.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  bool decoded = false;
  if (platform && readers) {
    auto startup = reinterpret_cast<decltype(&MFStartup)>(GetProcAddress(platform, "MFStartup"));
    auto shutdown = reinterpret_cast<decltype(&MFShutdown)>(GetProcAddress(platform, "MFShutdown"));
    auto create = reinterpret_cast<decltype(&MFCreateMediaType)>(GetProcAddress(platform, "MFCreateMediaType"));
    auto open = reinterpret_cast<decltype(&MFCreateSourceReaderFromURL)>(GetProcAddress(readers,
        "MFCreateSourceReaderFromURL"));

    if (startup && shutdown && create && open && SUCCEEDED(startup(MF_VERSION, MFSTARTUP_LITE))) {
      decoded = read_pcm(path, pcm, capacity, open, create);
      shutdown();
    }
  }

  if (readers) FreeLibrary(readers);
  if (platform) FreeLibrary(platform);
  if (SUCCEEDED(initialized)) CoUninitialize();

  return decoded;
}
