# 城市范围扩展（兼容版）

[English](README.en.md)

《文明 VI：风云变幻》模组：城市可以在 4 环（或 5 环）以内工作、购买单元格和建造。基于 [Civ6DllLoader](https://github.com/sociometry/Civ6DllLoader) 的 GameCore 插件，加载器已随附。

版本 1.1.0。创意工坊：<https://steamcommunity.com/sharedfiles/filedetails/?id=3857527441>

## 效果

新增开局设置“城市工作范围（环数）”：3（原版）、4（默认）或 5。在这个范围内的己方单元格上：

- 市民可以工作；城市面板的“管理公民”能显示这些格子，可以手动分配或撤下市民；
- 城市可以用金币购买单元格（买地界面跟着变）；
- 可以放置区域和奇观（放置界面跟着变）；
- 城市自动分配市民、AI 的城市和选址都会用到这些格子。人类玩家和 AI 一样。

另外：

- 判断城市“境内”有什么、没有写明格数的条件（例如“城市拥有某种地貌”）跟随该设置；写明了格数的条件（例如“3个单元格范围内”）保持原样。
- 文化边界扩张规则、城市最小间距不变。选 3 环时一切与原版相同。
- 最多 5 环（理由见实现说明第 4 节）。

开局设置（高级选项）：

| 选项 | 默认 | 可选值 |
|---|---|---|
| 城市工作范围（环数） | 4 | 3 环（与原版相同）、4 环（每座城市最多 61 个单元格）、5 环（每座城市最多 91 个单元格） |

设置随存档保存，一局之中不变；多人游戏以主机的设置为准。

## 安装

1. 二选一：
   - 在创意工坊订阅（链接见本页开头）；
   - 或从 [Releases](https://github.com/bingyang1132/civ6-expanded-city-range/releases) 下载 `CityRange-1.1.0.zip`，把里面的 `CityRange` 文件夹解压到游戏的 Mods 文件夹（`文档\My Games\Sid Meier's Civilization VI\Mods\`）。
2. 在游戏的“额外内容”里启用 “城市范围扩展（兼容版）”。
3. 开一局（新游戏或读档都行）。第一次会自动装好加载器 Civ6DllLoader 并提示重启游戏，重启一次即可，以后加载器会自动更新。主菜单右上角齿轮面板里的“启用游戏核心插件”要勾上。
4. 已经装过加载器的（主菜单右上角有齿轮按钮）：启用后完全退出游戏，再重新启动。

## 兼容性和注意事项

- 可与“和而不同”（HD）一起使用。
- 已知限制：HD 的部分脚本（例如在玩家地块上生成资源后的处理）只照顾 3 环内的格子；第三方模组 More Lenses 的建造者透镜会把 3 环外显示为灰色。这些是对方的代码，不影响本模组的功能。
- 按格子计数的加成（例如按海岸、沙漠格子数给产出的建筑和信仰）会随环数变大。
- 可与 [文明6性能优化](https://steamcommunity.com/sharedfiles/filedetails/?id=3856548311) 和 [文明6性能优化-可选插件](https://steamcommunity.com/sharedfiles/filedetails/?id=3856548507) 同时启用，也可与 [政策卡掉卡修复（兼容版）](https://github.com/bingyang1132/civ6-policy-expiry-fix) 同时启用。
- **不要与同功能的其他模组同时启用**（例如创意工坊的 [Workable 4th Ring](https://steamcommunity.com/sharedfiles/filedetails/?id=3220078106)，或其他四环插件）。如果同功能的另一个插件已经先生效，本插件不生效，并在日志里写明。
- **与不基于 Civ6DllLoader 的 DLL 模组（整体替换游戏核心的模组）不保证兼容；基于 Civ6DllLoader 的 DLL 模组原则上都兼容。遇到 bug 时，请优先检查是否启用了不基于 Civ6DllLoader 的 DLL 模组。**
- 需要“风云变幻”。只支持当前游戏版本；游戏更新后，插件发现版本不对会自动不生效、写一行日志，游戏按原版运行。
- 多人游戏：所有玩家需启用相同的模组，以主机的设置为准。多人游戏没有测试过。
- 存档：没有本模组的旧存档，开着本模组读取时按 3 环（与原版相同）。用 4 环或 5 环开的局，**关掉本模组后读档没有测试过**（按代码推断不会崩溃，但外环上的市民可能暂时不产出），建议一局之中不要停用。
- 环数越大，城市结算要看的格子越多（3/4/5 环每城 37/61/91 格），过回合的计算量按比例增加。
- 实机测试（2026-12-16）：单独启用、与文明6性能优化的插件同时启用，功能均正常，加载器日志里没有冲突或拒载。

日志：游戏用户文件夹（文档下的文明6文件夹）里的 `Logs\Civ6DllLoader_Loader.log`。正常时有 `[CityRange] version 1.1.0 loading`、`[CityRange] active; …` 和 `[CityRange] city work range = N rings (…)`；出问题时，日志里会写明原因。

## 致谢

感谢 PhantomJ_M 对模组社区的贡献。PhantomJ_M 的 [Workable 4th Ring](https://steamcommunity.com/sharedfiles/filedetails/?id=3220078106) 和 Civ6DllLoader 框架不兼容。本模组是完全独立的实现，目的是兼容 Civ6DllLoader，让大家可以同时启用性能优化和这个功能。独立实现的说明见 [CLEANROOM.md](CLEANROOM.md)，功能需求见 [REQUIREMENTS.md](REQUIREMENTS.md)。

Civ6DllLoader 的薄壳和加载器本体经加载器作者同意随附（原样未改，见 [THIRD_PARTY_Civ6DllLoader.txt](THIRD_PARTY_Civ6DllLoader.txt)）：<https://github.com/sociometry/Civ6DllLoader>。

感谢 Claude 的协助。此致谢仅针对这份工作本身，不代表对任何公司的认可。

## 从源码构建

需要：Visual Studio 2022 或 Build Tools（C++ x64）、Python 3（不用装额外的包）、[Civ6DllLoader 1.5.5](https://github.com/sociometry/Civ6DllLoader/releases) 的发布包（解压即可；`SDK\HookAPI.h` 不随本仓库分发，sha256 `e1c74f2e8800b07c107e499a3d6ce1c6ed8f7fd94d319995619b354b016ae8f5`）。

```
build.cmd <解压目录>\SDK
```

`build.cmd` 核对加载器文件的 sha256，检查模组 id 与加载器接入的 SQL 一致，编译插件，组装 `out\Mods\CityRange\`（复制到游戏的 Mods 文件夹即可）。本仓库不含测试。

## 目录

| 路径 | 内容 |
|---|---|
| `CityRange/src/` | 插件源码和版本资源 |
| `CityRange/mod/` | 模组文件夹模板：modinfo、开局设置、中英文文字、加载器接入用的 `Config/CityRange_LoaderShell.sql` |
| `common/` | 和姊妹模组共用的代码：日志、版本核对、读取开局设置 |
| `scripts/check_mod_ids.py` | 构建时检查模组 id |
| `REQUIREMENTS.md` | 功能需求 |
| `CLEANROOM.md` | 独立实现说明 |

## 许可

本模组与 Firaxis Games、2K 没有关联，也未经其认可；仓库和发布包里不含任何游戏文件。

MIT（[LICENSE](LICENSE)）。不包括随附的两个 Civ6DllLoader 文件，见 [THIRD_PARTY_Civ6DllLoader.txt](THIRD_PARTY_Civ6DllLoader.txt)。

源码对应实现仓库的提交 `a87ca19`（2026-12-16）。
