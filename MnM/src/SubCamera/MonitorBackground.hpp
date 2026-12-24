#pragma once
#include <Windows.h>
#include <wincodec.h>
#include <wrl/client.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <vector>

namespace character_monitor {
struct BackgroundImage {
    unsigned width{}, height{};
    std::vector<std::uint8_t> rgba;
};
inline HRESULT read_background(const std::filesystem::path& path, BackgroundImage& output) {
    using Microsoft::WRL::ComPtr;
    const HRESULT apartment = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    struct Apartment { bool release; ~Apartment() { if (release) CoUninitialize(); } }
        cleanup{SUCCEEDED(apartment)};
    if (FAILED(apartment) && apartment != RPC_E_CHANGED_MODE) return apartment;
    ComPtr<IWICImagingFactory> factory;
    HRESULT hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(&factory));
    if (FAILED(hr)) return hr;
    ComPtr<IWICBitmapDecoder> decoder;
    hr = factory->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ,
        WICDecodeMetadataCacheOnLoad, &decoder);
    if (FAILED(hr)) return hr;
    ComPtr<IWICBitmapFrameDecode> frame;
    hr = decoder->GetFrame(0, &frame);
    if (FAILED(hr)) return hr;
    ComPtr<IWICFormatConverter> converter;
    hr = factory->CreateFormatConverter(&converter);
    if (FAILED(hr)) return hr;
    hr = converter->Initialize(frame.Get(), GUID_WICPixelFormat32bppRGBA,
        WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom);
    if (FAILED(hr)) return hr;
    BackgroundImage decoded;
    hr = converter->GetSize(&decoded.width, &decoded.height);
    if (FAILED(hr)) return hr;
    if (!decoded.width || !decoded.height || decoded.width > 4096 || decoded.height > 4096)
        return E_INVALIDARG;
    decoded.rgba.resize(std::size_t(decoded.width) * decoded.height * 4);
    hr = converter->CopyPixels(nullptr, decoded.width * 4,
        static_cast<UINT>(decoded.rgba.size()), decoded.rgba.data());
    if (SUCCEEDED(hr)) output = std::move(decoded);
    return hr;
}
// Bake the configured repeated UV transform once when the atlas size/PV changes.
// This keeps the native fullscreen pass unchanged and avoids per-frame CPU work.
inline std::vector<std::uint8_t> bake_background(const BackgroundImage& image,
    unsigned width, unsigned height, float tile_x, float tile_y, float off_x, float off_y) {
    if (!image.width || !image.height || !width || !height || width > 4096 || height > 4096
        || image.rgba.size() != std::size_t(image.width) * image.height * 4
        || !std::isfinite(tile_x) || !std::isfinite(tile_y)
        || !std::isfinite(off_x) || !std::isfinite(off_y)) return {};
    std::vector<std::uint8_t> pixels(std::size_t(width) * height * 4);
    auto repeat = [](int value, int size) { return (value % size + size) % size; };
    for (unsigned y = 0; y < height; ++y) {
        const float v = ((y + 0.5f) / height) * tile_y + off_y;
        const float sy = (v - std::floor(v)) * image.height - 0.5f;
        const int y0 = static_cast<int>(std::floor(sy));
        const float fy = sy - y0;
        for (unsigned x = 0; x < width; ++x) {
            const float u = ((x + 0.5f) / width) * tile_x + off_x;
            const float sx = (u - std::floor(u)) * image.width - 0.5f;
            const int x0 = static_cast<int>(std::floor(sx));
            const float fx = sx - x0;
            for (unsigned channel = 0; channel < 4; ++channel) {
                auto sample = [&](int xx, int yy) {
                    return float(image.rgba[(std::size_t(repeat(yy, image.height)) *
                        image.width + repeat(xx, image.width)) * 4 + channel]);
                };
                const float top = sample(x0, y0) * (1 - fx) + sample(x0 + 1, y0) * fx;
                const float bottom = sample(x0, y0 + 1) * (1 - fx) + sample(x0 + 1, y0 + 1) * fx;
                pixels[(std::size_t(y) * width + x) * 4 + channel] =
                    static_cast<std::uint8_t>(std::clamp(std::lround(top * (1 - fy) + bottom * fy), 0L, 255L));
            }
        }
    }
    return pixels;
}
}
