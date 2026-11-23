# 医院诊疗系统（Qt SQL 实验）

基于 Qt 5.12.11（MinGW 73 64 位）开发的医院诊疗系统，使用 QtSQL 模块 + View/Model 结构。
开发者：王祎豪（2024414300116）

## 功能

- 用户登录 / 注册（User 表验证，区分正确与错误凭据）
- 欢迎页通过 QStackedWidget 切换四个功能模块
- 患者管理：列表显示、关键字查询、添加（字段校验 + 主键查重）、修改、删除（二次确认）
- 医生管理：QSqlRelationalTableModel + QSqlRelationalDelegate，科室列下拉框编辑
- 科室管理：添加、删除（有医生占用时禁止删除）
- 操作记录：History 表记录所有增删改和登录注销操作

## 构建

```bash
qmake HospitalSystem.pro
mingw32-make
```

首次运行会在程序目录自动生成 hospital.db 并写入初始数据。

默认账号：admin / 123456
