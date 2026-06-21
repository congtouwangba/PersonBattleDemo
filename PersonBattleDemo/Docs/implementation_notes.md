# 开局一课客户端大作业 - 技术实现说明

文件名：刘炎烈-电子科技大学-开局一课客户端大作业

项目名称：PersonBattleDemo

开发环境：Unreal Engine 5.8，macOS，C++

姓名：刘炎烈

学校：电子科技大学

GitHub 链接：请在提交前替换为你的仓库地址

## 一、项目概述

本 demo 基于 UE5 官方 First Person 模板扩展完成。玩法设计为蓝橙双人网络对战加 NPC 干扰：进入游戏后先显示双人选边界面，玩家可用鼠标点击蓝方、橙方和 Ready/Start 按钮；两个玩家都完成准备后，服务器开始同一局比赛。GameMode 会先清理默认模板小房间，再运行时生成封闭竞技场。服务器随后生成 14 个敌方人形 NPC，敌人会主动追踪最近玩家并进行近战攻击；场景中还会生成 4 个绿色友方守卫人形 NPC，并通过巡逻移动增强场景氛围。玩家可以射击 NPC 得分，也可以射击对方阵营玩家进行 PvP 对战。击杀 NPC 加 1 分，击败敌方玩家加 2 分，队伍达到目标分或完成 NPC 击杀目标后触发 Victory。

## 二、核心功能

1. 玩家功能

玩家角色由 `APBDCharacter` 实现，继承自 `ACharacter`。角色支持 WASD 移动、低灵敏度鼠标视角、空格跳跃和左键射击。射击逻辑使用服务器 RPC `ServerFire` 执行，服务器进行带半径的 Sweep 检测优先命中敌人，并调用 UE 的 Damage 系统造成伤害，随后通过 `MulticastFireFX` 在所有客户端显示射击轨迹。

2. 敌人功能

敌人由 `APBDEnemyCharacter` 实现，同样继承自 `ACharacter`。敌人只在服务器端执行 AI 逻辑，每帧寻找最近的存活玩家并朝目标移动；进入攻击距离后按冷却时间调用 `ApplyDamage` 攻击玩家。敌人生命值同步到客户端，生命值归零时由服务器销毁并通知 GameMode 计分。

3. 得分与胜利

`APBDPlayerState` 保存每名玩家的击杀数，并同步到客户端。`APBDGameState` 保存团队累计击杀、目标击杀数、胜利状态和最终击杀玩家名称。`APBDGameMode::HandleEnemyKilled` 负责在敌人死亡时更新分数，并在团队击杀数达到 8 时设置 Victory。HUD 使用更接近 FPS 的布局，包括准星、生命条、团队目标进度条、右上角击杀统计和胜利横幅。

4. 多人网络

项目使用 UE 的权威服务器模型。玩家位置、敌人位置、生命值、分数、比赛开始状态和胜利状态均通过 Replication 同步。射击和伤害判定在服务器执行，避免客户端自行修改分数或敌人生命值。Play In Editor 中可设置 Number of Players 为 2 或更多，并使用 Listen Server/Client 模式测试多人效果。为了更清晰展示多人，远端玩家拥有可见角色模型，HUD 会投影显示队友标记。

## 三、关键代码文件

- `Source/PersonBattleDemo/PBDCharacter.h/.cpp`：第一人称玩家、输入、射击、血量、死亡重生。
- `Source/PersonBattleDemo/PBDEnemyCharacter.h/.cpp`：敌人追踪、近战攻击、受伤死亡。
- `Source/PersonBattleDemo/PBDGameMode.h/.cpp`：默认 Pawn/HUD/GameState/PlayerState 设置、开局生成敌人、胜利判定。
- `Source/PersonBattleDemo/PBDGameState.h/.cpp`：团队目标进度和胜利状态同步。
- `Source/PersonBattleDemo/PBDPlayerState.h/.cpp`：玩家个人击杀分数同步。
- `Source/PersonBattleDemo/PBDHUD.h/.cpp`：准星、生命值、得分、目标进度、Victory 提示。

## 四、测试方式

1. 使用 UE5.8 打开 `PersonBattleDemo.uproject`。
2. 等待 C++ 编译完成。
3. 在 Play 设置中将 Number of Players 设置为 2。
4. Net Mode 选择 Play As Listen Server，或使用 New Editor Window。
5. 点击 Play 后会出现两个玩家窗口，敌人会在关卡中生成并追逐玩家。
6. 玩家用鼠标左键射击敌人，击杀 8 个敌人后 HUD 显示 Victory。

## 五、提交材料说明

提交材料包含：

- Demo 视频：建议录制 60 至 90 秒，展示双客户端、敌人追击攻击、玩家击杀敌人、分数变化和胜利提示。
- PDF 技术说明：本文档简要说明实现思路、关键代码和多人网络机制。
- GitHub 链接：将完整工程上传到 GitHub，并在 PDF 中替换 GitHub 链接占位文本。
