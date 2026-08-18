# 工业通信协议面试参考

先区分项目证据与岗位通用知识。题目应覆盖协议原理、Qt/C++ 接入、现场故障和选型权衡，而非只背名词。

## 通用框架

从以下角度选题：通信模型；寻址与数据模型；Qt/C++ 接入；超时、重连、去重和数据质量；认证与安全；实时性、互操作性和运维成本。

## Modbus RTU/TCP

关注站号、功能码、零基 PDU 地址、RTU 的 CRC、TCP 的 MBAP、异常响应、寄存器合并、32 位数据字节序和串行总线单在途事务。

- 为什么设备文档的 `40001` 在代码中常写为地址 `0`？
- 如何解析跨两个寄存器的 Float32，并处理 ABCD/CDAB/BADC/DCBA？
- 多从站每秒轮询时，如何合并连续地址并避免请求堆积？
- 为什么不应同时启用库内置重试和业务重试？
- 启停命令、阀门命令和设定值在断线后能否自动补发？
- 如何区分串口/TCP 连接状态和从站设备状态？

## Siemens S7

关注机架/槽位、DB、I/Q/M、字节与位偏移、块读取、PLC 系列差异、优化数据块和具体 SDK 边界。Qt 不自带 S7 协议栈，候选人应说明使用的库或仅掌握原理。

- DB1.DBX0.0、DBW、DBD 表达什么？BOOL、INT、REAL 如何解包？
- 为什么把多个离散变量合并成块读取？如何校验偏移范围？
- PLC 重启或网络抖动后如何恢复连接和上层数据状态？
- S7-1200/1500 优化数据块对绝对地址访问有什么影响？
- 如何设计协议适配器，使 UI 不依赖具体 S7 SDK？
- S7 与 Modbus 的数据模型、互操作性和配置成本如何权衡？

## OPC DA

OPC DA 通常依赖 Windows COM/DCOM，常见对象为 Server、Group、Item。关注同步/异步读写、回调、Quality、Timestamp、COM 公寓模型和 DCOM 配置。

- Server/Group/Item 如何对应上位机采集？Group 更新率有什么作用？
- 为什么 Value 之外还要保留 Quality 和 Timestamp？
- 跨机器 OPC DA 失败时，如何区分代码和 DCOM 配置问题？
- COM 回调线程与 Qt UI 线程如何协调？
- 旧设备只支持 OPC DA 时，跨平台新客户端如何接入或迁移？

## OPC UA

关注地址空间、NodeId、Attribute、Reference、Method、Event、Subscription、MonitoredItem、StatusCode、Endpoint、安全策略、证书与信任列表。

- NodeId、BrowseName、DisplayName 有何区别，配置应保存哪一个？
- Publishing Interval 与 Sampling Interval 如何配合？
- 队列溢出或 UI 消费过慢时如何处理？
- 证书不受信任和安全策略不匹配如何诊断？
- 断线后如何恢复 Session、Subscription 和 MonitoredItem？
- OPC UA 与 Modbus 相比，何时值得承担建模和安全配置成本？

## MQTT

关注 Broker、Topic、QoS、Session、Keep Alive、Retained Message、Last Will、TLS、ACL、幂等、顺序和消息过期。QoS 2 不等于业务动作恰好一次。

- QoS 0/1/2 的交付语义是什么？为什么仍需业务幂等？
- Retained Message、持久会话和 Last Will 分别解决什么？
- 如何设计遥测、状态、命令、应答和告警 Topic？
- 离线命令是否保留？怎样防止过期启停命令恢复后执行？
- Broker 重连后怎样恢复订阅、去重和设备状态？
- MQTT 与 OPC UA、Modbus 的适用边界如何区分？

## 综合设计

- PLC 使用 S7，仪表使用 Modbus，第三方要求 OPC UA，云端使用 MQTT：如何分层并统一数据模型？
- 如何统一不同协议的 Value、Quality、Timestamp、Source 和通信状态？
- 采集正常但数据库断开时，如何保证显示不受影响？
- 模拟器、虚拟串口、Mock、录制回放和故障注入各覆盖什么？
- 如何设计安全写入：权限、确认、请求 ID、反馈、审计和断线策略？

## 评价边界

- 只背术语：基础。
- 能描述 API 但说不清状态、线程和异常：及格。
- 能结合数据模型、可靠性和排障：良好。
- 能完成跨协议选型、统一质量、安全和可测试性设计：优秀。
