# 变流器单机开发工具

## 项目简介

变流器单机开发工具是一个基于 Qt 的桌面应用程序，用于变流器设备的参数监控、调试、波形分析和系统管理。

**版本**: V023.1123.A02

## 主要功能模块

### 1. 核心窗口类

#### mainwidget.cpp / mainwidget.h / mainwidget.ui
**主窗口模块**
- 应用程序主界面框架
- 管理所有子模块的显示和切换
- 处理用户登录、权限管理
- 状态栏信息显示（用户、通讯状态、运行状态等）
- 参数导入导出功能
- 全局信号与槽的连接管理

#### title_widget.cpp / title_widget.h
**标题栏组件**
- 自定义窗口标题栏
- 功能按钮管理（系统信息、参数监控、事件记录、示波器、波形分析、通讯测试、浮动窗口等）
- 皮肤切换、最小化、关闭等窗口控制
- 用户菜单（登录、用户管理、角色管理等）

#### content_widget.cpp / content_widget.h
**内容显示组件**
- 主要内容区域的基础容器

---

### 2. 功能模块

#### parawidget.cpp / parawidget.h
**参数监控模块**
- 实时监控变流器参数
- 参数分组显示
- 参数值读取和显示
- 支持添加到波形监控
- 支持添加到浮动窗口

#### syspara.cpp / syspara.h / syspara.ui
**系统参数/系统信息模块**
- 显示系统基本信息
- 运行状态监控
- 告警/故障信息显示
- 运行参数显示

#### sysdebug.cpp / sysdebug.h / sysdebug.ui
**系统调试模块**（已隐藏）
- 系统调试功能
- 设备控制指令
- 调试参数设置

#### sysevent.cpp / sysevent.h / sysevent.ui
**事件记录模块**
- 系统事件日志查询
- 操作记录显示
- 支持日志清除（需权限）
- 事件时间筛选

---

### 3. 波形分析模块

#### qcplot.cpp / qcplot.h
**波形绘图基础类**
- 波形绘制的基础功能封装

#### qcustomplot.cpp / qcustomplot.h
**第三方图表库**
- QCustomPlot 库，用于高性能数据可视化
- 支持多种图表类型

#### cplotrtdata.cpp / cplotrtdata.h
**实时数据绘图**
- 实时波形数据处理

#### waveplot.cpp / waveplot.h / waveplot.ui
**示波器/实时波形模块**
- 实时波形采集和显示
- 多通道波形监控
- 波形缩放、移动
- 波形数据导出

#### wavefaultplot.cpp / wavefaultplot.h / wavefaultplot.ui
**故障波形分析模块**
- 故障波形记录查询
- 故障波形回放
- 故障数据分析
- 波形图片导出

---

### 4. 通讯模块

#### socketswidget.cpp / socketswidget.h / socketswidget.ui
**通讯测试模块**
- TCP/Socket 通讯测试
- 参数读写操作
- 通讯数据包监控
- 设备连接管理

#### tcpsocket.cpp / tcpsocket.h
**TCP Socket 封装**
- TCP 客户端实现
- 数据收发处理
- 连接状态管理

#### ttiansockets.cpp / ttiansockets.h
**通讯协议处理**
- 设备通讯协议实现
- 数据打包和解析

---

### 5. 对话框模块

#### dlglogin.cpp / dlglogin.h / dlglogin.ui
**登录对话框**
- 用户登录界面
- 账号密码验证

#### dlgmanuser.cpp / dlgmanuser.h / dlgmanuser.ui
**用户管理对话框**
- 用户添加、删除、修改
- 用户权限设置

#### dlg_role.cpp / dlg_role.h / dlg_role.ui
**角色权限管理**
- 角色权限配置
- 功能模块权限设置
- 数据区域权限设置

#### dlg_about.cpp / dlg_about.h / dlg_about.ui
**关于对话框**
- 软件版本信息
- 公司信息

#### dlg_paras.cpp / dlg_paras.h / dlg_paras.ui
**参数设置对话框**
- 参数配置界面

#### dlg_write.cpp / dlg_write.h / dlg_write.ui
**参数写入对话框**
- 单个参数写入

#### dlg_writedi.cpp / dlg_writedi.h / dlg_writedi.ui
**DI 参数写入对话框**
- 数字量输入参数写入

#### dlg_plot.cpp / dlg_plot.h / dlg_plot.ui
**波形配置对话框**
- 波形通道选择
- 波形显示参数设置

#### dlg_syspara.cpp / dlg_syspara.h / dlg_syspara.ui
**系统参数设置对话框**
- 系统级参数配置

#### dlg_paranet.cpp / dlg_paranet.h / dlg_paranet.ui
**网络参数对话框**
- 网络配置参数

#### dlg_communix.cpp / dlg_communix.h / dlg_communix.ui
**通讯设置对话框**
- 通讯参数配置
- 连接设置

#### dlg_faultch.cpp / dlg_faultch.h / dlg_faultch.ui
**故障通道对话框**
- 故障通道查询

#### dlgfaultmsg.cpp / dlgfaultmsg.h / dlgfaultmsg.ui
**故障信息对话框**
- 故障详细信息显示

#### dlg_win1.cpp / dlg_win1.h / dlg_win1.ui
**启动窗口/引导窗口**
- 应用程序启动界面
- 设备选择或初始配置

---

### 6. 浮动窗口模块

#### floatingwin.cpp / floatingwin.h / floatingwin.ui
**浮动窗口**
- 参数浮动显示窗口
- 实时数据监控
- 可拖拽、置顶显示

---

### 7. 自定义控件

#### push_button.cpp / push_button.h
**自定义按钮**
- 带图标的按钮控件
- 支持皮肤切换

#### tool_button.cpp / tool_button.h
**工具栏按钮**
- 主工具栏专用按钮
- 支持选中状态显示

#### account_item.cpp / account_item.h
**账户列表项**
- 用户管理列表项控件

#### deskdockwidget.cpp / deskdockwidget.h / deskdockwidget.ui / deskdockwidget.qrc
**停靠窗口部件**
- 可停靠的窗口组件

#### drop_shadow_widget.cpp / drop_shadow_widget.h
**阴影效果组件**
- 窗口阴影效果实现

#### loading_widget.cpp / loading_widget.h
**加载动画组件**
- 数据加载时的等待动画

#### msg_box.cpp / msg_box.h
**自定义消息框**
- 定制化的消息提示框

#### tooltip.cpp / tooltip.h
**工具提示**
- 自定义 Tooltip 显示

#### kill_mummy_widget.cpp / kill_mummy_widget.h
**占位组件**
- 预留模块或测试组件

---

### 8. 配置和事件模块

#### chconfig.cpp / chconfig.h / chconfig.ui
**通道配置**
- 采集通道配置

#### cheventcfg.cpp / cheventcfg.h / cheventcfg.ui
**事件配置**
- 事件类型配置

#### cfg_net_widget.cpp / cfg_net_widget.h
**网络配置组件**
- 网络参数界面组件

---

### 9. 数据库和工具类

#### mysql_util.cpp / mysql_util.h
**数据库工具类**
- SQLite 数据库封装
- SQL 语句执行
- 查询结果处理

#### util.cpp / util.h
**通用工具类**
- 皮肤管理
- 配置文件读写
- 其他辅助功能

#### common.cpp / common.h
**公共函数库**
- 通用函数集合

#### md5_util.h
**MD5 加密工具**
- 密码加密处理

---

### 10. 头文件

#### globalpara.h
**全局参数定义**
- 全局常量
- 配置参数

#### para.h
**参数结构定义**
- 参数数据结构

#### mydefin.h
**宏定义文件**
- 系统宏定义
- 常量定义

#### qtinclude.h
**Qt 头文件包含**
- 统一管理 Qt 相关头文件

---

### 11. 主程序

#### main.cpp
**程序入口**
- 应用程序初始化
- 样式表加载
- 字体设置
- 主窗口启动

---

## 权限管理

系统支持四级用户权限：
- **普通用户** (Level 0)：基本查看权限
- **高级用户** (Level 1)：参数修改权限
- **研发用户** (Level 2)：系统配置权限
- **超级用户** (Level 3)：完全管理权限

## 数据存储

- **数据库**: 使用 SQLite 存储参数配置、用户信息、事件日志
- **配置文件**: INI 格式存储系统配置
- **CSV 文件**: 参数导入导出
- **波形数据**: 二进制格式存储

## 目录结构

```
Data/           # 数据目录
  ACDC/        # ACDC 变流器数据
  DCDC/        # DCDC 变流器数据
  DCAC/        # DCAC 变流器数据
  */FaultWave/     # 故障波形数据
  */RtWave/        # 实时波形数据
  */EventLog/      # 事件日志
  */Export/        # 导出文件
Base/           # 基础数据
NetLink/        # 网络配置
qss/            # 样式表文件
```

## 编译环境

- **开发工具**: Qt Creator
- **Qt 版本**: Qt 5.x
- **编译器**: MSVC 或 MinGW
- **操作系统**: Windows

## 第三方库

- **QCustomPlot**: 图表绘制库
- **SQLite**: 嵌入式数据库
