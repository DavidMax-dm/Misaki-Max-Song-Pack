# Misaki & Max Song Pack

本仓库提供 Windows x64 版的两个 Project DIVA Mega Mix+ 插件源码。歌曲、舞台、PV 数据和游戏本体需另行准备。

| 目录 | 输出 | 功能 |
| --- | --- | --- |
| [MnM](MnM) | `Misaki&MaxSongPack.dll` | 扩展脚本、角色眼睛、HRC UV 动画、相机身高适配、子相机、相机装饰、XHD Rim、完整反射 |
| [SekaiPostEffects](SekaiPostEffects) | `SekaiPostEffects.dll` | SEKAI 后处理、景深、镜头光晕、颜色调整及与 MNM 的渲染联动 |

## 编译

使用 Visual Studio 2022 的 C++ 桌面开发工具、Windows SDK 和 CMake 3.20 或更高版本。在仓库根目录运行 `build.cmd`，两个 DLL 会输出到 `build/bin/Release`。编译不会自动安装插件。

也可在 x64 Native Tools 命令提示符中运行 `build.cmd ninja`，需要将 Ninja 加入 PATH。输出目录为 `build-ninja/bin`。

## 安装

将两份 DLL 放在歌曲包的 config.toml 旁，在现有 dll 数组中保留其他必需插件并加入以下两个文件名。

```toml
dll = ["Misaki&MaxSongPack.dll", "SekaiPostEffects.dll"]

[reflection]
resolution_scale = 4
```

Sekai 也支持放在 plugins 子目录，使用该布局时将对应条目改为 `plugins/SekaiPostEffects.dll`。只加载一份。完整反射和子相机已集成到 MNM，请勿同时启用独立的 FullReflection.dll 和 SubCamera.dll。

## 回归测试

```bat
cmake -S . -B build-test -G "Visual Studio 17 2022" -A x64 -DBUILD_TESTING=ON
cmake --build build-test --config Release --parallel
ctest --test-dir build-test -C Release --output-on-failure
```

Sekai 测试程序单独运行。SekaiPostEffectsSyncTest 的完整 GPU 测试需要额外的本地测试素材。

## 依赖和资源

extern 包含构建所需的 Detours x64 静态库和头文件、MinHook、zlib、TOML 支持及贴图读取代码。第三方组件沿用各自许可。MNM 的着色器和遮罩由资源编译器嵌入 DLL。日常编译使用已生成的资源。可选的 XHDRim/generate.py 依赖额外的着色器工作目录、Pillow 和 fxc.exe，运行前需设置 DIVA_SHADER_TOOLS 和 DIVA_SHADER_CSO。
