# 深蓝回声 · HADAL

轻触海水，留下一段旋律。下潜四千米，听大海的回答。

手指越靠右，音调越高。按住指纹或空格下潜，松开停留，也可以选择自动下潜。到达四千米后，鲸会回应最近的十二个音符。建议戴耳机。

在项目根目录运行 `python -m http.server 8000`，访问 http://localhost:8000/ 。GitHub Pages 可选择 main 分支根目录。

网页无需构建。render/ 包含 C++ 渲染器、Python 声音合成和素材构建脚本。Canvas 和 Web Audio 负责实时互动。字体许可见根目录。
