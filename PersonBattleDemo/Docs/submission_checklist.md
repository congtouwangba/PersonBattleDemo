# 提交前操作清单

## 1. 打开工程

双击或用 UE5.8 打开：

`/Users/liuyize/Desktop/game/game/PersonBattleDemo/PersonBattleDemo.uproject`

如果弹出是否重新编译，选择 Yes。当前工程已在本机通过 `PersonBattleDemoEditor Mac Development` 编译。

## 2. 测试多人 demo

在 UE 编辑器顶部 Play 按钮旁边打开 Play 设置：

- Number of Players：2
- Net Mode：Play As Listen Server
- 建议勾选 New Editor Window，方便录屏展示两个窗口

点击 Play 后，关卡会生成 8 个敌人。操作方式：

- WASD：移动
- Mouse：视角
- Space：跳跃
- Left Mouse Button：射击

HUD 会显示 Health、Your kills、Team objective。击杀 8 个敌人后显示 Victory。

## 3. 录制 Demo 视频

建议录制 60 至 90 秒，包含这些镜头：

- 两个玩家窗口同时运行，证明多人网络
- 敌人追逐并攻击玩家，证明 AI 与攻击
- 玩家射击并击败敌人，证明战斗闭环
- HUD 分数变化，证明得分
- Team objective 达到 8/8 后显示 Victory

## 4. 替换 PDF 信息

已生成 PDF：

`/Users/liuyize/Desktop/game/game/PersonBattleDemo/output/pdf/姓名-学校-开局一课客户端大作业.pdf`

请把文件名以及 PDF 内的以下内容替换成真实信息：

- 姓名
- 学校
- GitHub 链接

可先修改：

`/Users/liuyize/Desktop/game/game/PersonBattleDemo/Docs/implementation_notes.md`

如需重新生成 PDF，运行：

`/Users/liuyize/.cache/codex-runtimes/codex-primary-runtime/dependencies/python/bin/python3 /Users/liuyize/Desktop/game/game/PersonBattleDemo/Tools/generate_submission_pdf.py`

## 5. GitHub

上传完整 `PersonBattleDemo` 工程，至少包含：

- `Config/`
- `Content/`
- `Source/`
- `PersonBattleDemo.uproject`
- `Docs/`
- `output/pdf/`

不要只上传源码，否则 UE 资源和地图会缺失。
