# CChart

## Introduction

CChart is a simple and convenient curve plotting library. It can draw many kinds of 2D and 3D curves. It is based on C++ and Win32 API.

The prototype of CChart is CPlot, which has been extensively extended. CPlot's official website is [http://cplot.sourceforge.net/](http://cplot.sourceforge.net/); thanks to its author, Todd Clements.

The author originally developed CChart with Microsoft Visual C++ 6.0. It is now compiled with Microsoft Visual Studio 2026; other versions of Visual Studio are not guaranteed.

The author is not a professional programmer, so the code is not especially standard and the comments are incomplete. The author has tried to make the code somewhat self-documenting.

Further information can be obtained at [www.cchart.net](http://www.cchart.net), and the author can be contacted by e-mail at [baita00@hotmail.com](mailto:baita00@hotmail.com).

## Introduction of the open-source version CChart

The open-source version of CChart is the kernel of the full CChart. All kernel functions and kernel algorithms are included, but some extended functions are excluded, including K-line charts, radar charts, huge-data charts, and so on.

## Target users

- Mainly for programmers who use Microsoft Visual C++ and want to draw data curves easily.
- Through DLL mode, CChart can also be used in C#, Visual Basic .NET, Visual Basic 6, Visual Fortran, Delphi, BCB, MinGW, HTML, and other languages or IDEs.

## Features

- **Full-featured.** The open-source version can draw a variety of 2D and 3D curves, such as line charts, contour charts, cloud charts, pie charts, bar charts, scatter charts, etc. The full version can also draw area charts, histograms, polar charts, Gantt charts, radar charts, waterfall charts, thermal charts, box charts, spectrum charts, etc. It also supports the drawing of various dashboard interfaces.

- **Plenty of internal options.** The curve itself and other parts, including the title, coordinate axes, legend, background, image annotations, message responses, right-click menus, and other elements, provide a large number of options and custom methods.

- **Friendly user interface.** The calling interface is simplified as much as possible. Without special requirements, delicate images can usually be drawn with only a few lines of code.

- **Good compatibility.** The code uses only the Win32/Win64 API and no framework code such as MFC or Qt. Users are therefore not limited to a particular framework.

- **Built-in thread safety.** CChart can be used safely in a multi-threaded environment without crashes.

- **32-bit and 64-bit compatible.** It can compile into 32-bit or 64-bit programs.

- **Multiple rendering backends.** GDI/GDI+ and DirectX are available.

- **Cross-platform.** The full version of CChart supports both Windows and Linux.

## Quick start

### 1. Compile the library files

- Open `Source/Plot.sln` and build the static library.
- Open `Dll/CChart.sln` and build the dynamic-link library.

### 2. Header files

When programming with a static library, include either `Source/Plot/PlotInterface.h` or `Source/Plot/Wrapper/Chart.h`.

When programming with a dynamic library, include `Source/Plot/Wrapper/Chart.h`, but modify it slightly first. Copy the file and change the two lines at the beginning of the file from:

```cpp
//#define CChart_API __declspec(dllimport)
#define CChart_API
```

to:

```cpp
#define CChart_API __declspec(dllimport)
//#define CChart_API
```

### 3. Resource files

When using a static library, include the resource file.

For VC6 (Visual C++ 6.0), add the following line through **View → Resource Includes**:

```cpp
#include "Plot\Resources\PlotResources.rc"
```

In higher versions of Visual Studio, right-click the resource file, choose **Include Resource**, and enter the same line.

In the project properties, set **Additional resource include directories** to:

```text
Plot\Resources
```

Using dynamic libraries does not require setting up resource files.

## FAQs

**Q1: When using static libraries, compilation fails with the following error. How can I fix it?**

```text
fatal error C1076: compiler limit: internal heap limit reached; use /Zm to specify a higher limit
```

**A1:** Add `/Zm600` to the compilation options.

---

## CChart 简介

CChart 是一款简单方便的曲线绘制库，基于 C++ 和 Win32 API，可以绘制多种二维、三维曲线。

CChart 的原型是 CPlot，已经在其基础上进行了大量扩充。CPlot 的官方网址是 [http://cplot.sourceforge.net/](http://cplot.sourceforge.net/)，感谢其作者 Todd Clements。

作者最初使用 Microsoft Visual C++ 6.0 开发，但目前使用 Visual Studio 2026 编译，其余版本的编译器未进行验证。

作者不是专业程序员，因此代码并不特别规范，特别是注释并不完整，但作者已尽量使代码具有一定的自注释功能。

可以访问 [www.cchart.net](http://www.cchart.net) 获得进一步信息，亦可通过电子邮件 [baita00@hotmail.com](mailto:baita00@hotmail.com) 联系作者。

## CChart 开源版本介绍

CChart 开源版本是 CChart 完整版本的核心，包含 CChart 的全部核心功能及全部核心算法，但不包括一些扩展功能，包括但不仅限于 K 线图绘制、雷达图、巨量图绘制等。

## CChart 的目标用户

- 主要针对使用 Microsoft Visual C++、希望方便地实现数据曲线绘制的软件开发人员。
- 通过 DLL 模式，CChart 也可以用于 C#、Visual Basic .NET、Visual Basic 6、Visual Fortran、Delphi、BCB、MinGW、HTML 等语言或 IDE。

## CChart 的特点

- **功能全面。** 开源版本可以绘制多种二维、三维曲线，如折线图、等高线图、云图、饼图、柱图、散点图等；完整版本还可以绘制面积图、直方图、极线图、甘特图、雷达图、瀑布图、热图、箱型图、频谱图等，同时支持多种仪表盘界面的绘制。

- **内部选项丰富。** 无论是曲线本身，还是标题、坐标轴、图例、背景、图像注释等部分，都有大量选项可供设置；甚至消息响应、右键菜单等元素，也提供了自定义方法。

- **用户界面友好。** 尽可能地简化调用接口。在没有特殊要求的情况下，一般只用几句代码就可以画出精致的图像。

- **兼容性好。** 开发中只使用了最基础的 Win32/Win64 API，并没有使用任何框架代码（如 MFC、Qt 等）。因此，用户程序所受限制很小，不会局限于某种框架。

- **内置线程安全性。** 可以放心地在多线程环境中使用，避免崩溃。

- **兼容 32 位和 64 位。** 可以编译 32 位程序，也可以编译 64 位程序。

- **多渲染后端。** 可选 GDI/GDI+，也可选 DirectX。

- **跨平台。** CChart 完整版本既支持 Windows，也支持 Linux。

## 快速开始

### 1. 首先编译库文件

- 打开 `Source/Plot.sln`，编译出静态链接库。
- 打开 `Dll/CChart.sln`，编译出动态链接库。

### 2. 头文件

使用静态库编程时，需要包含的头文件是 `Source/Plot/PlotInterface.h`，或者 `Source/Plot/Wrapper/Chart.h`。

使用动态库编程时，需要包含的头文件是 `Source/Plot/Wrapper/Chart.h`，但需要略加修改。可以拷贝该文件，把文件开头的两行：

```cpp
//#define CChart_API __declspec(dllimport)
#define CChart_API
```

修改如下：

```cpp
#define CChart_API __declspec(dllimport)
//#define CChart_API
```

### 3. 资源文件

使用静态库时，请包含资源文件。

在 VC6（Visual C++ 6.0）中，可通过 **View → Resource Includes** 菜单添加：

```cpp
#include "Plot\Resources\PlotResources.rc"
```

在高版本 Visual Studio 中，可以右键点击资源文件并选择“资源包括”，填写同一行。

同时，还需要在项目属性中设置 **Additional resource include directories** 为：

```text
Plot\Resources
```

使用动态库不需要设置资源文件。

## 常见问题

**Q1：使用静态库时出现如下编译错误，怎么解决？**

```text
fatal error C1076: compiler limit: internal heap limit reached; use /Zm to specify a higher limit
```

**A1：** 在编译选项中添加 `/Zm600` 即可。
