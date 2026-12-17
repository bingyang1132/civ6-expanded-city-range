# 更新日志 / Changelog

## 1.1.0（2026-12-16）

- 第一个公开版本。开局设置“城市工作范围（环数）”：3（原版）/ 4（默认）/ 5；范围内的己方单元格可以工作、购买、放置区域和奇观，自动分配和 AI 同样适用；没写格数的“城市境内”类条件跟随环数。
- 自带 Civ6DllLoader 1.5.5 的薄壳和加载器本体（原样未改，经加载器作者同意随附），第一次开局自动安装加载器。
- 2026-12-16 实机测试通过：单独启用、与文明6性能优化的插件同时启用。
- 源码对应实现仓库的提交 `a87ca19`；独立实现的说明见 [CLEANROOM.md](CLEANROOM.md)。（1.0.0 是使用旧内部名的开发版本，没有发布；它的开局设置不再读取。）

---

- First public release. Setup option "City Work Range (Rings)": 3 (base game) / 4 (default) / 5; owned tiles within the range can be worked, bought and used for districts and wonders, by automatic assignment and the AI too; "in the city's borders" conditions that name no distance follow the ring count.
- Includes the shell and runtime of Civ6DllLoader 1.5.5 (unchanged, with the loader author's permission); the loader installs itself in the first game.
- In-game test passed on 2026-12-16: alone and together with the Civ6 Performance plugins.
- The source corresponds to commit `a87ca19` of the implementation repository; about the independent implementation: [CLEANROOM.md](CLEANROOM.md). (1.0.0 was a development version under an old internal name and was never released; its setup value is not read.)
