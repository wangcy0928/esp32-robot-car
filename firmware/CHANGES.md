# Changes from the competition firmware

This firmware keeps the competition code as it was: same hardware, pins, gains, thresholds, waypoints, web endpoints and page layout. It fixes seven reliability problems found when reviewing that code and adds nothing else. Like the original, the code stays short and lightly commented: it is 43 lines longer, and each change carries only a `[FIX n]` tag and this file explains them.

本版本只修比赛代码的 7 个可靠性问题，其余一律不变：硬件、引脚、增益、阈值、航点、网页接口和布局都和比赛代码相同。和原代码一样保持简短、少注释：只多 43 行，代码里每处改动只标一个 `[FIX n]`，详细说明都在本文件里。

| # | Problem / 问题 | Fix / 修改 |
|---|---|---|
| 1 | In WEB mode the car kept driving at the last speed if the laptop disconnected. / WEB 模式下电脑断开后，车按最后的速度继续开。 | If the mode is WEB and no client is connected to the access point, speed and turn are set to 0. Uses no packets, so it costs no HP. NAV and WALL keep running. / 检查热点上是否还有设备连接；WEB 模式下没有连接就停车。不发数据包，不扣血；自主模式不受影响。 |
| 2 | With the Vive signal lost, `sync(5)` ran on both receivers every loop, stalling the loop ~100 ms per pass. A single receiver that dropped out was never re-synced. / Vive 丢信号时每圈两次 `sync(5)`，每圈卡约 100 ms；单个接收器掉线后永远不会重新同步。 | At most one `sync(2)` (~25 ms) every 250 ms, for whichever receiver is not receiving. The per-frame Vive printing is removed. / 每 250 ms 最多同步一次（约 25 ms），哪个接收器掉线就同步哪个。去掉了每帧的 Vive 打印。 |
| 3 | Jump rejection compared each pose with the last accepted one. If the robot moved >800 units while the signal was bad, every later frame was rejected and navigation stopped for good. / 跳变检测只和上一次被接受的位姿比较；信号不好期间车移动超过 800，之后每一帧都被丢弃，导航永久失效。 | Five large jumps in a row mean the robot really moved, so the pose is accepted again; after 0.5 s without a valid pose, the next one is accepted as a fresh start. / 连续 5 帧都是“跳变”，说明车真的移动了，重新接受；0.5 秒没有有效位姿就重新开始。 |
| 4 | The front ToF filter rejected close readings that jumped >50 mm from the last accepted value, which never updated, so a suddenly appearing obstacle was ignored. / 前方 ToF 滤波的参考值不更新，突然出现的近距离障碍物会被一直忽略。 | A jump is rejected only as a one-sample spike; if two raw readings in a row agree, the new distance is accepted (50 ms later). / 只剔除单次尖峰；连续两次读数一致就接受。 |
| 5 | `attack()` used `delay()` for ~4.1 s, freezing the web server, Vive and TopHat. / `attack()` 用 `delay()` 卡住主循环约 4.1 秒。 | Same servo sequence and timing as a state machine; motors stay stopped during the attack, as before. / 改成状态机，舵机动作和时间与原来相同，期间电机保持停止。 |
| 6 | The 16-bit PCNT counter resets at ±32767; the speed computed across the reset was off by ~32767, about once a minute of driving. / 16 位计数器回零时算出的转速错约 32767，大约每开一分钟出现一次。 | `encDelta()` corrects the difference across the reset. / `encDelta()` 修正回零时的差值。 |
| 7 | Holding a key auto-repeated +50 about 30 times a second with no upper limit on speed. / 按住按键时每秒自动累加 +50 约 30 次，速度没有上限。 | Virtual joystick sets absolute speed and turn, sends only when the value changes, at most every 200 ms and only after the previous request returned (the rate limiting used in the course's lecture 22 demo); release sends stop at once. Key auto-repeat is ignored, and the firmware caps speed at ±800 and turn at ±600. / 虚拟摇杆直接给出速度和转向，只在数值变化时发送，最多每 200 ms 一次，且上一条返回后才发下一条；松手立即停车。忽略按键自动连发，固件限制速度 ±800、转向 ±600。 |

Also: the access-point password is now a placeholder (`CHANGE_ME`); set your own before flashing.

另外：Wi-Fi 热点密码改成了占位符 `CHANGE_ME`，烧录前请改成自己的密码。

## Testing / 测试

`tests/run_tests.sh` compiles this firmware on a PC against stub ESP32 headers and replays the scenarios behind fixes 1–6; all eleven checks pass. (The competition code fails four of the same scenarios: watchdog, Vive stall, Vive lock-out, ToF lock-out.) The joystick was tested in a browser: about 80 mouse moves in 2 s produced 10 requests, holding still sent none after the last change, and release sent `speed=0&turn=0`.

These tests check the logic, not the hardware. This firmware has not been compiled with the ESP32 toolchain or run on the robot; flash it and test on the car before relying on it.

这些测试只验证逻辑，没有用 ESP32 工具链编译，也没有在真车上运行过。使用前请先烧录到车上测试。
