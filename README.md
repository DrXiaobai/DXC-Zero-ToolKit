### README ###

# DXC Zero CLI / DXC Zero 命令行工具

## English

DXC Zero is a lightweight command-line shell written in C++ for Linux. It loads commands from `data/command.data` and launches independent executable modules.

### Features

- Custom command registration
- Independent C/C++ modules
- Directory navigation
- File and directory operations
- Hex file viewing
- Recursive directory listing
- Image viewing

### Built-in Commands

| Command | Description |
|---|---|
| `ls [directory]` | List files and directories |
| `tree-ls [directory]` | List a directory as a tree |
| `cat <file>...` | Print file contents |
| `touch <file>...` | Create files |
| `mkdir <directory>...` | Create directories |
| `rm <file-or-directory>...` | Remove files or directories |
| `mv <source> <destination>` | Rename or move files |
| `pwd` | Print the current directory |
| `hex-view <file>` | View file contents as hexadecimal |
| `image-view <image>` | Open an image |
| `iv <image>` | Alias of `image-view` |
| `cd [directory]` | Change directory |
| `clear` | Clear the terminal |
| `commands` | List registered commands |
| `version`, `ver` | Print the version |
| `exit` | Exit DXC Zero |

### Requirements

- Linux
- GCC
- G++
- GNU Make
- SDL2 development package, required by `image-view`

On Ubuntu/Debian:

```bash
sudo apt update
sudo apt install build-essential pkg-config libsdl2-dev
```

### Build

Run the following command in the repository root:

```bash
make
```

Rebuild from scratch:

```bash
make clean
make
```

### Run

```bash
./dxcZ-main
```

Run it from the repository root so that it can find `data/command.data` and the `modules/` directory.

### Project Structure

```text
DXC-Zero-ToolKit/
├── dxcZ-main.cpp
├── Makefile
├── data/
│   └── command.data
├── header/
│   └── defines.h
├── src-modules/
│   ├── cat.c
│   ├── ls.c
│   └── ...
└── modules/
```

### Command Configuration

Commands are registered in `data/command.data` using this format:

```text
command-name executable-path
```

Example:

```text
ls ./modules/ls
tree-ls ./modules/tree-ls
```

Lines beginning with `#` are comments.

### Adding a Module

1. Create a C source file in `src-modules/`.
2. Implement a normal executable entry point:

```c
int main(int argc, char *argv[])
{
    return 0;
}
```

3. Add a Makefile rule if the output name differs from the source name.

```makefile
modules/example: src-modules/example.c | modules
	$(CC) $(CPPFLAGS) $(CFLAGS) $< -o $@
```

4. Register the command in `data/command.data`:

```text
example ./modules/example
```

---

## 中文

DXC Zero 是一个使用 C++ 编写的轻量级 Linux 命令行工具。它会读取 `data/command.data`，并启动独立的可执行模块来处理命令。

### 功能

- 自定义命令注册
- 独立 C/C++ 模块
- 切换工作目录
- 文件和目录操作
- 十六进制查看文件
- 树形列出目录
- 查看图片

### 内置命令

| 命令 | 功能 |
|---|---|
| `ls [目录]` | 列出文件和目录 |
| `tree-ls [目录]` | 树形列出目录 |
| `cat <文件>...` | 输出文件内容 |
| `touch <文件>...` | 创建文件 |
| `mkdir <目录>...` | 创建目录 |
| `rm <文件或目录>...` | 删除文件或目录 |
| `mv <源> <目标>` | 移动或重命名文件 |
| `pwd` | 显示当前目录 |
| `hex-view <文件>` | 十六进制查看文件 |
| `image-view <图片>` | 打开图片 |
| `iv <图片>` | `image-view` 的别名 |
| `cd [目录]` | 切换目录 |
| `clear` | 清屏 |
| `commands` | 列出已注册命令 |
| `version`、`ver` | 显示版本 |
| `exit` | 退出 DXC Zero |

### 环境要求

- Linux
- GCC
- G++
- GNU Make
- SDL2 开发包，供 `image-view` 使用

Ubuntu/Debian 系统可运行：

```bash
sudo apt update
sudo apt install build-essential pkg-config libsdl2-dev
```

### 编译

请在仓库根目录运行：

```bash
make
```

重新完整编译：

```bash
make clean
make
```

清理编译产物：

```bash
make clean
```

### 运行

```bash
./dxcZ-main
```

请从仓库根目录运行，以便程序找到 `data/command.data` 和 `modules/`。

### 项目结构

```text
DXC-Zero-ToolKit/
├── dxcZ-main.cpp
├── Makefile
├── data/
│   └── command.data
├── header/
│   └── defines.h
├── src-modules/
│   ├── cat.c
│   ├── ls.c
│   └── ...
└── modules/
```

### 命令配置

命令注册在 `data/command.data` 中，格式为：

```text
命令名称 可执行文件路径
```

例如：

```text
ls ./modules/ls
tree-ls ./modules/tree-ls
```

以 `#` 开头的行是注释。

### 添加新模块

1. 在 `src-modules/` 中创建 C 源文件。
2. 实现可执行程序入口：

```c
int main(int argc, char *argv[])
{
    return 0;
}
```

3. 如果输出名称与源文件名称不同，在 Makefile 中添加编译规则：

```makefile
modules/example: src-modules/example.c | modules
	$(CC) $(CPPFLAGS) $(CFLAGS) $< -o $@
```

4. 在 `data/command.data` 中注册：

```text
example ./modules/example
```

## License / 开源许可证

### Apache License ###
Version 2.0, January 2004
http://www.apache.org/licenses/

TERMS AND CONDITIONS FOR USE, REPRODUCTION, AND DISTRIBUTION
1. Definitions.
"License" shall mean the terms and conditions for use, reproduction, and distribution as defined by Sections 1 through 9 of this document.
"Licensor" shall mean the copyright owner or entity authorized by the copyright owner that is granting the License.
"Legal Entity" shall mean the union of the acting entity and all other entities that control, are controlled by, or are under common control with that entity. For the purposes of this definition, "control" means (i) the power, direct or indirect, to cause the direction or management of such entity, whether by contract or otherwise, or (ii) ownership of fifty percent (50%) or more of the outstanding shares, or (iii) beneficial ownership of such entity.
"You" (or "Your") shall mean an individual or Legal Entity exercising permissions granted by this License.
"Source" form shall mean the preferred form for making modifications, including but not limited to software source code, documentation source, and configuration files.
"Object" form shall mean any form resulting from mechanical transformation or translation of a Source form, including but not limited to compiled object code, generated documentation, and conversions to other media types.
"Work" shall mean the work of authorship, whether in Source or Object form, made available under the License, as indicated by a copyright notice that is included in or attached to the work (an example is provided in the Appendix below).
"Derivative Works" shall mean any work, whether in Source or Object form, that is based on (or derived from) the Work and for which the editorial revisions, annotations, elaborations, or other modifications represent, as a whole, an original work of authorship. For the purposes of this License, Derivative Works shall not include works that remain separable from, or merely link (or bind by name) to the interfaces of, the Work and Derivative Works thereof.
"Contribution" shall mean any work of authorship, including the original version of the Work and any modifications or additions to that Work or Derivative Works thereof, that is intentionally submitted to Licensor for inclusion in the Work by the copyright owner or by an individual or Legal Entity authorized to submit on behalf of the copyright owner. For the purposes of this definition, "submitted" means any form of electronic, verbal, or written communication sent to the Licensor or its representatives, including but not limited to communication on electronic mailing lists, source code control systems, and issue tracking systems that are managed by, or on behalf of, the Licensor for the purpose of discussing and improving the Work, but excluding communication that is conspicuously marked or otherwise designated in writing by the copyright owner as "Not a Contribution."
"Contributor" shall mean Licensor and any individual or Legal Entity on behalf of whom a Contribution has been received by Licensor and subsequently incorporated within the Work.

2. Grant of Copyright License. Subject to the terms and conditions of this License, each Contributor hereby grants to You a perpetual, worldwide, non-exclusive, no-charge, royalty-free, irrevocable copyright license to reproduce, prepare Derivative Works of, publicly display, publicly perform, sublicense, and distribute the Work and such Derivative Works in Source or Object form.

3. Grant of Patent License. Subject to the terms and conditions of this License, each Contributor hereby grants to You a perpetual, worldwide, non-exclusive, no-charge, royalty-free, irrevocable (except as stated in this section) patent license to make, have made, use, offer to sell, sell, import, and otherwise transfer the Work, where such license applies only to those patent claims licensable by such Contributor that are necessarily infringed by their Contribution(s) alone or by combination of their Contribution(s) with the Work to which such Contribution(s) was submitted. If You institute patent litigation against any entity (including a cross-claim or counterclaim in a lawsuit) alleging that the Work or a Contribution incorporated within the Work constitutes direct or contributory patent infringement, then any patent licenses granted to You under this License for that Work shall terminate as of the date such litigation is filed.

4. Redistribution. You may reproduce and distribute copies of the Work or Derivative Works thereof in any medium, with or without modifications, and in Source or Object form, provided that You meet the following conditions:
You must give any other recipients of the Work or Derivative Works a copy of this License; and
You must cause any modified files to carry prominent notices stating that You changed the files; and
You must retain, in the Source form of any Derivative Works that You distribute, all copyright, patent, trademark, and attribution notices from the Source form of the Work, excluding those notices that do not pertain to any part of the Derivative Works; and
If the Work includes a "NOTICE" text file as part of its distribution, then any Derivative Works that You distribute must include a readable copy of the attribution notices contained within such NOTICE file, excluding those notices that do not pertain to any part of the Derivative Works, in at least one of the following places: within a NOTICE text file distributed as part of the Derivative Works; within the Source form or documentation, if provided along with the Derivative Works; or, within a display generated by the Derivative Works, if and wherever such third-party notices normally appear. The contents of the NOTICE file are for informational purposes only and do not modify the License. You may add Your own attribution notices within Derivative Works that You distribute, alongside or as an addendum to the NOTICE text from the Work, provided that such additional attribution notices cannot be construed as modifying the License.
You may add Your own copyright statement to Your modifications and may provide additional or different license terms and conditions for use, reproduction, or distribution of Your modifications, or for any such Derivative Works as a whole, provided Your use, reproduction, and distribution of the Work otherwise complies with the conditions stated in this License.

5. Submission of Contributions. Unless You explicitly state otherwise, any Contribution intentionally submitted for inclusion in the Work by You to the Licensor shall be under the terms and conditions of this License, without any additional terms or conditions. Notwithstanding the above, nothing herein shall supersede or modify the terms of any separate license agreement you may have executed with Licensor regarding such Contributions.

6. Trademarks. This License does not grant permission to use the trade names, trademarks, service marks, or product names of the Licensor, except as required for reasonable and customary use in describing the origin of the Work and reproducing the content of the NOTICE file.

7. Disclaimer of Warranty. Unless required by applicable law or agreed to in writing, Licensor provides the Work (and each Contributor provides its Contributions) on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied, including, without limitation, any warranties or conditions of TITLE, NON-INFRINGEMENT, MERCHANTABILITY, or FITNESS FOR A PARTICULAR PURPOSE. You are solely responsible for determining the appropriateness of using or redistributing the Work and assume any risks associated with Your exercise of permissions under this License.

8. Limitation of Liability. In no event and under no legal theory, whether in tort (including negligence), contract, or otherwise, unless required by applicable law (such as deliberate and grossly negligent acts) or agreed to in writing, shall any Contributor be liable to You for damages, including any direct, indirect, special, incidental, or consequential damages of any character arising as a result of this License or out of the use or inability to use the Work (including but not limited to damages for loss of goodwill, work stoppage, computer failure or malfunction, or any and all other commercial damages or losses), even if such Contributor has been advised of the possibility of such damages.

9. Accepting Warranty or Additional Liability. While redistributing the Work or Derivative Works thereof, You may choose to offer, and charge a fee for, acceptance of support, warranty, indemnity, or other liability obligations and/or rights consistent with this License. However, in accepting such obligations, You may act only on Your own behalf and on Your sole responsibility, not on behalf of any other Contributor, and only if You agree to indemnify, defend, and hold each Contributor harmless for any liability incurred by, or claims asserted against, such Contributor by reason of your accepting any such warranty or additional liability.

License terms are declared in the project repository.
许可证条款以项目仓库中的声明为准。

