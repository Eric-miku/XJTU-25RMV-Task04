# RMV第四次任务

这是一个用于 **Hikvision MVS 相机** 的 ROS 2 驱动节点，支持自动发现相机、实时图像采集和动态参数配置。该驱动可将相机采集的图像发布为标准 ROS 2 消息，同时支持断线重连和软件 Bayer 解码。

---

## 任务目标

1. **节点与设备连接**

   - 创建 ROS 2 节点 `hikvision_mvs_node`。
   - 自动发现并连接到指定 IP 或序列号的海康相机。
   - 支持相机断线后自动重连。

2. **图像数据发布**

   - 实时采集相机图像数据，尽量达到相机默认分辨率下的最高帧率。
   - 转换为标准 ROS 2 消息格式 `sensor_msgs/msg/Image`。
   - 将图像发布到可配置的 Topic（默认 `/image_raw`）。
   - 同步发布相机标定信息（`/camera_info`）。

3. **相机参数配置**

   - 通过 ROS 2 参数系统动态读取和设置：
     - 曝光时间 (`exposure_time`)
     - 增益 (`gain`)
     - 帧率 (`frame_rate`)
     - 图像格式 (`pixel_format`)（支持 Mono8、BGR8、RGB8 和 Bayer 格式）
   - 参数可在启动时配置，也可在运行时动态修改。

---

## 依赖

本包依赖以下 ROS 2 包和外部库：

- ROS 2 核心：`rclcpp`, `sensor_msgs`, `camera_info_manager`, `launch`, `launch_ros`
- 图像处理：`opencv`, `cv_bridge`
- Hikvision MVS SDK

安装依赖可使用 `rosdep`：

```bash
rosdep install --from-paths src --ignore-src -r -y
```

## 任务功能展示
根据任务目标，本项目实现了以下功能：
1. 基于海康威视MVS的ROS2节点编写、编译及运行；
2. 自动发现并连接到指定 IP 或序列号的海康相机并支持相机断线后自动重连；
3. 实时采集相机图像数据，尽量达到相机默认分辨率下的最高帧率；
4. 将图像发布到可配置的 Topic（默认 `/image_raw`）；
5. 通过 ROS 2 参数系统动态读取和设置。

### 功能1
图为节点编译并运行成功截图
![build_and_run](results/task_1_build_and_run.png)

### 功能2
图为自动连接和断线重连的终端打印
![自动连接和断线重连的终端打印](results/task_2.png)

### 功能3
图为launch默认参数下能够达到的最高帧率终端输出截图
![最高帧率终端输出截图](results/task_3_1.png)
![实际最高帧率](results/task_3_2.png)
从上图可以看出，即使理论帧率最高值为165,但是通过'ros2 topic hz /image_raw'查看到的实际最高帧率在150-157之间波动  

### 功能4
图为通过rviz2看到的节点发布的话题
![通过rviz2看到的节点发布的话题](results/task_4.png)

### 功能5
图为启动时配置参数
![图为启动时配置参数](results/task_5_launch.png)
- 图为运行时修改参数（分别为帧率、曝光和增益），因为代码中内置有将所有图片转换为彩图的函数，因此更改图像格式的截图不再展示
- 注：因为所有参数为double格式，因此需要到小数点后一位
- 将帧率更改为10。0,从终端输出可以看见更改成功的提示
![帧率](results/task_5_1.png)
- 将曝光更改为2000.0,从终端输出可以看见更改成功的提示
![曝光](results/task_5_2.png)
- 将增益更改为2,从终端输出可以看见更改成功的提示
![增益](results/task_5_3.png)