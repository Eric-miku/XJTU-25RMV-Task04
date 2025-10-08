#ifndef HIKVISION_MVS_NODE_H
#define HIKVISION_MVS_NODE_H

#include "hikvision_wrapper.h"
#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <sensor_msgs/msg/camera_info.hpp>
#include <camera_info_manager/camera_info_manager.hpp>
#include <memory>
#include <thread>
#include <atomic>
#include <opencv2/opencv.hpp>
#include <cv_bridge/cv_bridge.h>
// 海康威视像素格式定义
#ifndef PixelType_Gvsp_BayerRG8
#define PixelType_Gvsp_BayerRG8 0x01080009
#endif
#ifndef PixelType_Gvsp_BayerGR8
#define PixelType_Gvsp_BayerGR8 0x01080008
#endif
#ifndef PixelType_Gvsp_BayerGB8
#define PixelType_Gvsp_BayerGB8 0x0108000A
#endif
#ifndef PixelType_Gvsp_BayerBG8
#define PixelType_Gvsp_BayerBG8 0x0108000B
#endif

class HikvisionNode : public rclcpp::Node {
public:
    HikvisionNode();
    ~HikvisionNode();

private:
    void deviceSearchLoop(double search_interval);
    void imageGrabLoop();
    bool checkForKeyPress();  // ✅ 添加方法声明
    std::unique_ptr<sensor_msgs::msg::Image> convertFrameToMsg(const uint8_t* image_data, const MV_FRAME_OUT_INFO_EX& frameInfo);
    std::unique_ptr<sensor_msgs::msg::CameraInfo> getCameraInfo();

    // 成员变量
    HikvisionWrapper camera_;
    std::thread worker_thread_;
    std::atomic<bool> stop_signal_;
    std::atomic<bool> camera_initialized_;
    
    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr camera_pub_;
    rclcpp::Publisher<sensor_msgs::msg::CameraInfo>::SharedPtr camera_info_pub_;
    rclcpp::node_interfaces::OnSetParametersCallbackHandle::SharedPtr param_callback_handle_;
    std::shared_ptr<camera_info_manager::CameraInfoManager> camera_info_manager_;
    
    std::string camera_frame_id_;
    std::string camera_name_;
    std::string image_topic_;
    std::string camera_info_topic_;
    std::string pixel_format_str_;
    
    // ✅ 添加参数成员变量
    double exposure_time_;
    double gain_;
    double frame_rate_;
};

#endif // HIKVISION_MVS_NODE_H