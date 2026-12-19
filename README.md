# Misaki & Max Song Pack

在 Windows 上安装 Visual Studio 2022（使用 C++ 的桌面开发、Windows SDK）和 CMake 3.20 或更高版本。运行 build.cmd 生成 build/MisakiMaxSongPackMods.sln 并编译三个 x64 Release 插件。产物位于 build/bin/Release，不会自动安装。

| 模块目录 | 功能 | 游戏模组内相对路径 |
| --- | --- | --- |
| src/MisakiMaxSongPack | 效果脚本、PV 脚本、眼部材质、轮廓光等 | Misaki&MaxSongPack.dll |
| src/SekaiPostEffects | 后处理、景深、相机装饰等 | plugins/SekaiPostEffects.dll |
| src/SubCamera | 副相机与监视器渲染 | plugins/SubCamera.dll |

src/Shared/TextureLoader.cpp 负责 WIC 图片解码、DDS 解析、Mip 生成与 TXP 打包。extern 下保留 Detours、MinHook 和 TOML 头文件。

本仓库仅提供源码和构建所需的资源与依赖。编译完成后，按照表中路径手动放置三个 DLL。

如果 Visual Studio 生成器不可用，可使用 build.cmd ninja。使用 Ninja 时，在 VS 2022 x64 开发者命令提示符中运行

~~~bat
cmake -S . -B build-ninja -G Ninja -DCMAKE_NINJA_CMCLDEPS_RC=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build build-ninja --target PackDLLs --parallel 6
~~~

Ninja 产物位于 build-ninja/bin。可将 PackDLLs 换为表中模块目录的最后一段来单独编译。

## 参考项目与实现方式

感谢 ReDIVA 和 DivaModLoader 的开发者公开分享源码。

- [ReDIVA](https://github.com/korenkonder/ReDIVA) 的部分实现帮助我们理解游戏文件格式和资源加载流程。
- [DivaModLoader](https://github.com/blueskythlikesclouds/DivaModLoader) 的部分实现帮助我们分析插件加载流程以及插件与游戏之间的交互方式。

我们通过阅读这些实现来理解相关机制，再根据本项目的功能需求重新编写相应逻辑。我们没有直接复制这两个项目的实现代码，也没有将这两个项目的源码作为提示材料交给 AI 生成对应实现。项目开发过程中使用了 OpenAI Codex 辅助编程和测试。

上述说明仅涉及这两个参考项目。本项目直接使用的第三方库包括 Microsoft Detours、MinHook 和 toml++，相关文件位于 `extern/`，各自的版权和许可声明仍然适用。

