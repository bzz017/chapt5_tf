#include <iostream>
#include <rclcpp/time.hpp>
#include <rclcpp/timer.hpp>
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"  // 包含变换消息的头文件
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"  // 消息类型转换函数
#include "tf2/LinearMath/Quaternion.h"  // 包含四元数的头文件,为了设置旋转角度，需要使用四元数来表示旋转在3D空间中的方向
#include "tf2_ros/transform_broadcaster.h"  // 包含动态变换广播器的头文件
#include "chrono"
using namespace std::chrono_literals;


class DynamicTFBroadcaster : public rclcpp::Node
{
    std::shared_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;  // 动态TF广播器指针，用于发布动态坐标系变换
    rclcpp::TimerBase::SharedPtr timer_;  // 定时器指针，用于定时发布TF变换（10Hz）

public:
    /**
     * @brief 构造函数
     * @param name 节点名称
     * @details 创建动态TF广播器和定时器，定时器每100ms触发一次回调函数发布TF变换
     */
    DynamicTFBroadcaster(const std::string& name) : Node(name)
    {
        // 创建动态变换广播器（与静态广播器StaticTransformBroadcaster相对）
        tf_broadcaster_ = std::make_shared<tf2_ros::TransformBroadcaster>(this);

        RCLCPP_INFO(this->get_logger(), "Dynamic TF Broadcaster '%s' started!", name.c_str());

        // 创建定时器，用于定期发布变换（每100ms = 10Hz）
        timer_ = this->create_wall_timer(100ms, [this]() {
            // ============================================
            // base_link -> map
            // 平移: (2, 3, 0)
            // 旋转: 绕Z轴30度，即yaw = 30 * PI / 180.0 (0, 0, 30度)
            // ============================================

            geometry_msgs::msg::TransformStamped transform_base_link;  // 定义变换消息
            transform_base_link.header.stamp = this->get_clock()->now();  // 设置时间戳为当前时间
            transform_base_link.header.frame_id = "map";  // 设置父坐标系为map
            transform_base_link.child_frame_id = "base_link";  // 设置子坐标系为base_link

            // 设置平移向量 (translation)
            transform_base_link.transform.translation.x = 2.0;  // 子坐标系在父坐标系中的X偏移
            transform_base_link.transform.translation.y = 3.0;  // 子坐标系在父坐标系中的Y偏移
            transform_base_link.transform.translation.z = 0.0;  // 子坐标系在父坐标系中的Z偏移

            // 设置旋转四元数 (rotation)
            tf2::Quaternion q_base_link;  // 定义四元数对象
            q_base_link.setRPY(0.0, 0.0, 30.0 * M_PI / 180.0);  // 从欧拉角计算四元数，绕Z轴旋转30度
            transform_base_link.transform.rotation = tf2::toMsg(q_base_link);  // 转换为Quaternion消息，设置为变换消息的旋转部分

            // 发布变换
            tf_broadcaster_->sendTransform(transform_base_link);

            // 输出日志信息，显示发布的TF变换参数
            // 注意：TransformStamped没有.c_str()方法，需要分别输出各个字段
            RCLCPP_INFO(this->get_logger(), "Published TF: base_link -> map");
            RCLCPP_INFO(this->get_logger(), "  Translation: x=%.2f, y=%.2f, z=%.2f",
                transform_base_link.transform.translation.x,
                transform_base_link.transform.translation.y,
                transform_base_link.transform.translation.z);
            RCLCPP_INFO(this->get_logger(), "  Rotation: x=%.4f, y=%.4f, z=%.4f, w=%.4f",
                transform_base_link.transform.rotation.x,
                transform_base_link.transform.rotation.y,
                transform_base_link.transform.rotation.z,
                transform_base_link.transform.rotation.w);
        });
    }
};

/**
 * @brief 主函数
 * @param argc 命令行参数数量
 * @param argv 命令行参数数组
 * @return int 程序退出码
 */
int main(int argc, char* argv[])
{
    // 初始化ROS2
    rclcpp::init(argc, argv);

    // 创建动态TF广播器节点并运行
    auto node = std::make_shared<DynamicTFBroadcaster>("dynamic_tf_broadcaster");

    // 使用spin保持节点运行（阻塞式）
    rclcpp::spin(node);

    // 关闭ROS2
    rclcpp::shutdown();

    return 0;
}
