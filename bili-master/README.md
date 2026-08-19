# Qt Bilibili Interface and Live Preview Demo

这是一个使用 Qt Widgets 编写的 Bilibili 风格界面练习项目。当前代码包含：

- 主窗口、搜索栏、登录窗口和推荐页 UI。
- 通过网络请求加载 Bilibili 推荐接口返回的卡片信息和封面图。
- 基于 OBS/libobs 的直播伴侣窗口原型。
- Qt Resource System 管理的图标、字体、样式表和登录二维码等静态资源。

项目目前是界面和技术验证 Demo，不是完整的视频站客户端，也不具备真正的
视频播放、视频投稿上传、Bilibili 登录鉴权或推流能力。不要把个人账号
Cookie、真实二维码、直播密钥或受版权保护的视频提交到仓库。

## 当前功能边界

推荐页会请求 Bilibili 的公开推荐接口，并将返回的标题、作者、封面链接、
播放量、弹幕数、点赞数、发布时间和时长显示为卡片。

推荐卡片只显示数据和远程封面，点击卡片不会播放视频。项目中没有
`QMediaPlayer`、FFmpeg 播放逻辑，也没有创建 OBS 媒体源的代码，因此把
`mp4`、`flv` 或 `m3u8` 文件放进项目目录后，程序不会自动识别或播放它们。

左侧的“投稿”图标目前只有提示文字，没有连接到上传页面或上传接口。登录
窗口中的二维码是资源图片，尚未实现扫码轮询和登录状态管理。直播伴侣窗口
会初始化 libobs 并创建预览区域，但没有创建场景或添加显示器/窗口/媒体等
输入源，所以预览区域默认是黑色，这是当前代码状态的正常表现。

## 目录说明

```text
bili-master/
|- *.cpp / *.h             Qt 界面和业务代码
|- bilibili.pro            qmake 工程文件
|- res.qrc                 Qt 资源清单
|- res/
|  |- images/              已编译进程序的图标、登录页图片和 UI 图片
|  |- qss/default.qss      全局样式表
|  `- ttf/danmaku.ttf      程序加载的字体
|- qrcode/
|  `- libqrencode/         二维码相关头文件
|- data/                   OBS 运行时数据目录，供 libobs/插件运行时使用
`- build/                  本地构建产物，不应提交
```

`res/` 下的文件属于 Qt 资源。资源路径以 `:/` 开头，例如：

```cpp
QIcon icon(":/res/images/icon.png");
QFile file(":/res/qss/default.qss");
```

因此，`res/images` 中的图片不是“放进去就生效”：新增或替换资源时，还必须
在 `res.qrc` 中登记对应的 `<file>` 条目，然后重新运行 qmake 并构建。

## 推荐页的数据和封面来自哪里

推荐页的流程如下：

1. `recommand_panel.cpp` 请求 Bilibili 推荐接口。
2. 返回的 JSON 被解析为 `PlayData`。
3. `play_item.cpp` 使用其中的 `pic` 字段加载远程封面。
4. `PlayItem` 显示标题、作者、时长、播放量、弹幕数、点赞数和发布时间。

当前读取的字段包括：

```text
pic                 封面图片 URL
title               视频标题
owner.name          UP 主名称
duration            时长，单位秒
pubdate             发布时间戳，单位秒
stat.danmaku        弹幕数
stat.view           播放量
stat.like           点赞数
```

推荐封面不是存放在本项目中的本地图片，而是通过网络下载。网络不可用、接口
字段变化、接口限流或 CDN 图片无法访问时，推荐卡片可能为空，或卡片没有封面。
当前项目没有本地缓存和离线推荐数据作为回退。

## 静态图片、二维码和文本放置位置

### UI 图片和图标

用于按钮、导航、登录页、二维码、头像占位图等的静态图片放在：

```text
res/images/
```

新增一张本地封面或图标的完整步骤：

1. 将图片放到 `res/images/` 或其子目录。例如：

   ```text
   res/images/covers/demo-cover.png
   ```

2. 在 `res.qrc` 的 `<qresource>` 内加入：

   ```xml
   <file>res/images/covers/demo-cover.png</file>
   ```

3. 在代码中使用资源路径：

   ```cpp
   QPixmap cover(":/res/images/covers/demo-cover.png");
   ```

4. 重新运行 qmake，再构建项目。

项目当前的登录二维码使用 `:/res/images/qrcode-2.png`。若替换二维码图片，
保持这个文件名直接覆盖即可；如果改名，则同时修改 `res.qrc` 和
`login_dlg.cpp` 中的路径。

### 样式和字体

- 全局样式表：`res/qss/default.qss`
- 弹幕字体：`res/ttf/danmaku.ttf`
- 翻译文件：`bilibili_zh_CN.ts`

界面中的很多文字直接写在 `.cpp` 文件中，例如“我要开播”“未选分类”和
直播页的昵称。需要统一维护文案时，建议后续将文案抽到翻译文件或独立配置，
但当前代码尚未实现这一层配置。

## 本地视频、封面和文案的推荐组织方式

当前程序没有本地视频库功能。为了后续实现播放或投稿页面，建议在项目根目录
新增以下目录，但不要把大体积视频提交到 Git：

```text
assets/
|- videos/                 本地视频文件，例如 demo-001.mp4
|- covers/                 视频封面，例如 demo-001.jpg
`- metadata/
   `- videos.json          视频标题、简介和统计信息
```

推荐的 `assets/metadata/videos.json` 格式：

```json
{
  "videos": [
    {
      "id": "demo-001",
      "file": "assets/videos/demo-001.mp4",
      "cover": "assets/covers/demo-001.jpg",
      "title": "Qt 本地视频播放示例",
      "author": "demo-user",
      "description": "用于本地测试的说明文本。",
      "duration": 95,
      "views": 0,
      "danmaku": 0,
      "likes": 0,
      "publishedAt": "2026-08-19T00:00:00+08:00"
    }
  ]
}
```

这只是为后续开发约定的目录和数据格式，当前代码不会读取这个 JSON，也不会
扫描 `assets/videos`。要使本地资源真正生效，需要补充以下功能：

1. 使用 `QFile` 和 `QJsonDocument` 读取 `videos.json`。
2. 将 JSON 字段转换为推荐卡片需要的数据。
3. 使用 `QMediaPlayer` 和 `QVideoWidget`，或使用 libobs 的媒体源，打开
   `file` 字段指向的视频。
4. 使用 `QPixmap` 或现有的图片控件加载 `cover` 字段指向的封面。
5. 为标题、简介、作者和播放统计创建详情页或编辑页面。

本地视频不建议加入 `res.qrc`：Qt 会把资源编译进可执行文件，视频会让
构建产物异常庞大，也不适合替换和调试。视频应作为磁盘文件保存在
`assets/videos/`，封面可以作为磁盘文件或 Qt Resource；大量封面也更适合
放在 `assets/covers/`。

建议将本机视频目录加入 `.gitignore`，避免误提交隐私文件和大文件：

```gitignore
assets/videos/
assets/covers/
assets/metadata/local-*.json
```

如果需要提交可复现的示例，可以只保留一个体积很小、可公开分发的视频，或
只提交 `videos.example.json`，让使用者自行复制为本地配置。

## 从零跑通推荐页

推荐页依赖网络和 libobs 编译环境。建议按以下顺序验证。

### 1. 准备 Qt

项目使用 qmake，原有构建目录显示为 Qt 6.5.3 MinGW 64 位。至少需要：

- Qt 6.5.3 或兼容的 Qt 6 版本。
- MinGW 64 位 Kit，且 Qt 与编译器架构一致。
- Qt 模块：`Core`、`Gui`、`Widgets`、`Network`。

在 Qt Creator 中打开 `bilibili.pro`，选择 64 位 MinGW Kit。

### 2. 准备 OBS/libobs 开发环境

代码在 `app.cpp`、`main_window.cpp` 和 `live_push_window.cpp` 中包含
`obs.h` 和 `obs-module.h`，并调用了 `obs_startup`、`obs_load_all_modules`、
`obs_reset_video` 和 `obs_display_create`。

当前仓库没有可直接用于编译的 libobs 头文件和导入库，且 `bilibili.pro` 也
没有配置 `INCLUDEPATH` 与 `LIBS`。因此，刚克隆的工程不能仅靠 Qt 直接
编译通过，必须先准备与 Qt Kit **同一编译器和同一位数**的 OBS/libobs 开发
文件。

在 `bilibili.pro` 中按本机 OBS 源码和构建输出目录补充类似配置：

```qmake
OBS_ROOT = C:/dev/obs-studio
OBS_INCLUDE = $$OBS_ROOT/libobs
OBS_LIB = C:/dev/obs-build/libobs

INCLUDEPATH += $$OBS_INCLUDE
DEPENDPATH += $$OBS_INCLUDE
LIBS += -L$$OBS_LIB -llibobs
```

上面的目录只是示例。`obs.h` 所在目录、导入库名称和输出目录会随 OBS 的
构建方式变化。使用 MinGW Qt 时，必须使用 MinGW 能链接的 libobs；不能把
MSVC 编译出的导入库直接拿给 MinGW 工程链接。

### 3. 准备运行时文件

编译完成后，运行目录除了 Qt DLL 外，还需要匹配版本的 OBS 运行时文件。
典型结构如下：

```text
<运行目录>/
|- bilibili.exe
|- libobs.dll
|- libobs-opengl.dll
|- data/
|- obs-plugins/
|  `- 64bit/
`- Qt6Core.dll、Qt6Gui.dll、Qt6Widgets.dll、Qt6Network.dll 等 Qt 运行库
```

仓库中的 `data/` 是 OBS 数据目录的一部分，但仅复制 `data/` 不足以运行
直播预览。还需要与 libobs 匹配的核心 DLL、图形模块和插件 DLL。二进制文件
通常不会提交到 Git，请从同一套 OBS 构建产物或兼容发行包中取得。

程序会打印当前工作目录。建议从包含 `data/`、`obs-plugins/` 和运行时 DLL
的目录启动程序，避免 OBS 模块和数据文件找不到。

### 4. 重新运行 qmake 并构建

修改 `bilibili.pro` 后，在 Qt Creator 中执行：

1. 清理旧构建目录或新建构建目录。
2. 运行 qmake。
3. 构建 Debug 或 Release。
4. 将所需 Qt 和 OBS 运行时文件部署到生成的可执行文件目录。

命令行示例：

```powershell
qmake bilibili.pro
mingw32-make
```

`qmake` 和 `mingw32-make` 必须来自选定的 Qt/MinGW Kit。

### 5. 启动和检查

1. 启动程序后确认主窗口显示图标、样式和登录界面资源。
2. 切换到推荐页，确认网络请求成功并能加载推荐卡片。
3. 点击“我要开播”打开直播伴侣原型窗口。
4. 直播窗口能打开且不提示 DLL 缺失，说明 libobs 基础运行时已就绪。

直播预览默认黑屏并不表示部署一定失败。当前代码没有调用创建场景、创建
显示器捕获、窗口捕获或媒体源的 API，也没有将源添加到场景中。

## 常见问题

### `obs.h: No such file or directory`

没有配置 OBS/libobs 的头文件目录。检查 `bilibili.pro` 的 `INCLUDEPATH`，
确保其中直接包含 `obs.h` 所在目录。

### 链接时报 `undefined reference to obs_*`

找到了头文件，但没有链接 libobs。检查 `LIBS += -L... -llibobs` 中的库目录、
库名、编译器类型和 32/64 位是否匹配。

### 运行时报缺少 `libobs.dll` 或 `libobs-opengl.dll`

将与编译时一致的 OBS 运行时 DLL 放到可执行文件所在目录，并同时部署
`data/` 和插件目录。

### 推荐卡片为空或没有封面

检查网络是否可访问 Bilibili 接口和图片 CDN。项目依赖在线接口，未实现本地
缓存、鉴权、重试、超时提示和离线数据。

### 新增图片后提示资源找不到

确认文件已在 `res/` 下，并已登记到 `res.qrc`。修改资源清单后必须重新运行
qmake 和构建。

### 放入本地视频后没有播放

这是预期行为。当前项目没有读取 `assets/videos/`、没有播放器，也没有 OBS
媒体源创建逻辑。请先实现本地视频加载和播放功能，再使用前述目录结构。

## 安全和版权说明

- 不要在仓库中保存真实账号 Cookie、扫码令牌、直播推流地址或直播密钥。
- 只使用自己拥有版权或已获授权的视频、封面、头像和音乐素材。
- Bilibili 推荐接口和返回字段可能随时变化；本项目仅用于学习和界面验证。
- 在接入真实登录、投稿或直播能力前，应使用平台官方文档和合规的授权流程。
