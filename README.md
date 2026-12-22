# 两只小鸟 · BirdPair

[**下载 BirdPair.exe（Windows 10 / 11 x64）**](https://github.com/jin-zi-xuan/BirdPair/raw/refs/heads/main/BirdPair.exe)

保存到桌面，双击运行即可。只需要这一个文件。小鸟会出现在主屏幕右下角，偶尔散步、转身、对望，再靠在一起。

![两只鸟的四种姿势](check.png)

- **单击**小鸟，播放 42 帧歪头蹭脸动画，冒出一颗爱心。
- **按住左键拖动**，把它们一起移到喜欢的位置。
- **右键**可以点播轮流跳高、双鸟舞会、打瞌睡、来回顶球、互相鞠躬或贴贴，也可以停止散步、切换三种大小或退出。停止散步后仍会变换姿势。

程序离线运行，不设置开机启动。退出后删除 EXE 即可。文件没有数字签名，Windows 可能显示未知发布者提示。请核对来源和校验值，有疑虑时请勿运行。

## 构建

在 Debian x86-64 下使用 GCC、GNU binutils 和 ImageMagick，进入项目副本运行 `bash build.sh`。图像已嵌入程序。构建时只链接 Windows 系统 API。插画素材仅供本项目展示，原作者保留相关权利。

SHA-256
    d9e81f554b14e44ba9dbca4445317f82042ce42684e25f92e247db8a61b46835  BirdPair.exe
