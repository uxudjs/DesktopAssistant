# Desktop Assistant（Qt桌面助手）

## 简介
Desktop Assistant 是一个基于 Qt 的桌面助手应用，提供天气预报、每日格言、重要日期提醒和备忘录管理等功能。应用使用 SQLite 数据库存储数据，并通过网络 API 获取实时信息。

## 项目概述
- **技术栈**：Qt (C++), SQLite, QNetworkAccessManager
- **功能亮点**：实时天气、随机格言与图片、日期提醒、备忘录管理
- **适用平台**：Windows (可扩展)
- **应用名称**：desktop-assistant

## 特性
- **天气模块**：显示当前天气和未来 4 天预报，支持手动刷新。数据来源于和风天气 API。
- **格言与重要日模块**：随机显示励志格言和图片，支持添加/编辑重要日期，并计算距离天数。
- **备忘录模块**：支持添加、编辑、删除备忘录，最多显示前 3 条记录，双击查看详情。
- **数据库管理**：使用单例模式管理 SQLite 连接，支持外键约束和自动建表。
- **UI 优化**：圆角窗口、阴影效果、加载动画和 QSS 样式表。

## 截图
以下是应用的主要界面截图。

### 主界面
<img src="images/main_interface.png" alt="主界面图片" width="30%">

### 天气模块
<img src="images/weather_module.gif" alt="天气模块图片" width="30%">

### 格言与重要日模块
<img src="images/tips_important_day_module.gif" alt="格言重要日模块图片" width="30%">

### 重要日管理界面
<img src="images/important_day_module.png" alt="备忘录管理界面图片" width="30%">

### 备忘录管理界面
<img src="images/memo_module.png" alt="备忘录管理界面" width="30%">

## 构建与测试

使用 Qt 6、C++17、qmake 和 SQLite 驱动。可用 Qt Creator 打开 `code/sd-desktop-assistant.pro` 构建。Linux 可在仓库根目录执行以下命令。

```sh
mkdir -p build/app build/tests build/records
(cd build/app && qmake6 ../../code/sd-desktop-assistant.pro && make -j2)
(cd build/tests && qmake6 ../../tests/weather.pro && make -j2 && QT_QPA_PLATFORM=offscreen ./weather-tests)
(cd build/records && qmake6 ../../tests/records.pro && make -j2 && QT_QPA_PLATFORM=offscreen ./records-tests)
```

备忘录与重要日测试使用独立的 SQLite 测试库，覆盖同名记录的选择、修改、删除和首页显示条数。天气与格言测试使用本地模拟回复，不需要真实凭据或网络。格言背景图为可选资源。若有自备的 JPG 图片，放到 `code/img/tipsimg/` 后重新运行 qmake 即可。没有图片时使用浅色背景。

## 使用指南
1. **启动应用**：运行可执行文件，自动加载天气和格言数据。
2. **天气刷新**：点击天气模块的更新按钮。
3. **添加重要日期**：点击格言模块的 "+" 按钮，输入标题和日期。
4. **管理备忘录**：点击备忘录模块的 "+" 按钮添加，双击列表项编辑/查看。
5. **数据库位置**：数据存储在 `%APPDATA%/MyOrg/sd-desktop-assistant/data.db`。

**注意**：
- 天气和格言需要网络。每个模块同时只允许一次刷新，单次请求最多等待 15 秒。
- 在 Qt Creator 的运行环境或启动应用的进程环境设置 `QWEATHER_API_KEY`。使用自己的和风天气项目时，同时设置 `QWEATHER_API_HOST` 为控制台提供的主机名，只填写域名，例如 `your-project.re.qweatherapi.com`。省略主机名时沿用原来的项目主机。
- 密钥通过 [X-QW-Api-Key 请求头](https://dev.qweather.com/docs/configuration/authentication/) 发送。未设置密钥时天气模块会提示配置，其他模块仍可使用。不要将凭据保存到源文件、共享构建配置或日志。

## 作者
[uxudjs](https://github.com/uxudjs)
[charles06-l](https://github.com/charles06-l)
[xfr1688](https://github.com/xfr1688)
[JDJD060520](https://github.com/JDJD060520)
[purple308](https://github.com/purple308)
[clinedddd](https://github.com/clinedddd)
[lmnb66778](https://github.com/lmnb66778)

---

如果您有问题或建议，请在 Issues 中提出。感谢使用！
