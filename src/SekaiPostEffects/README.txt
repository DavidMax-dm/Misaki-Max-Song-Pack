SekaiPostEffectsPlugin / MM+ / 2026-11-24

来源：旧 sekai_post_effects 的 src/tests/vendor/CMakeLists，安装DLL与本地 build_msvc_new 的DLL哈希一致：358793E2B61A70E0A4E9D8F7122B867BADA3CB19F0672B7C98CCFCC305D599C7。
安装前DLL与修改前源码保存在 .backup/20261124_before_overlay_scope。
以后源码维护在本目录；所有备份放 .backup。

新行为：Light Overlay 不再对完整游戏画面做全屏调色。先保存游戏底图 B，合成 Mesh Flare、旧光斑和 Incident Light 得 C，再输出 B + Overlay(C,L) - Overlay(B,L)。L 保留原来的明暗颜色、位置渐变和逐通道Overlay公式。
没有覆盖效果时 C=B，恢复精确的底图颜色；存在覆盖效果时只改变其颜色贡献。Multiply等效果保留其对背景的原有混合；LUT、Vignette、DoF、Solarization仍按原功能影响画面，不在本次隔离范围内。
这是一种用户指定的新合成行为，主动偏离PJSK原本的全屏Light Overlay顺序。输出仍受目标颜色格式范围限制。
原DSC与指令171不需要更改。本包不包含歌曲资源，不自动安装。

修改主要文件：src/overlay_scope.inc、src/mesh_native.inc、src/plugin.cpp。
测试：SekaiCamDecoTest（新增背景不变、覆盖差值染色、Alpha保持），SekaiPostEffectsSyncTest，SekaiPvSessionTest 全通过。
未实机验证。本次额外使用两个按分辨率复用的颜色纹理；启用Light Overlay时执行一次底图复制与一次全屏差值合成，无GPU读回或每帧文件扫描。
构建：VS2022 x64开发环境下 cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release，然后 cmake --build build。

2026-11-25????????????????????????? release/OVERLAY_REPLAY_FIX.txt?
