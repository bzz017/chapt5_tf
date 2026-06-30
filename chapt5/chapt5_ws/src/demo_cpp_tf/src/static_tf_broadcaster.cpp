#include <iostream>
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"  // 包含变换消息的头文件
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"  // 消息类型转换函数
#include "tf2/LinearMath/Quaternion.h"  // 包含四元数的头文件,为了设置旋转角度，需要使用四元数来表示旋转在3D空间中的方向
#include "tf2_ros/static_transform_broadcaster.h"  // 包含静态变换广播器的头文件


class StaticTFBroadcaster : public rclcpp::Node
{
    std::shared_ptr<tf2_ros::StaticTransformBroadcaster> tf_broadcaster_;

public:
    StaticTFBroadcaster(const std::string& name) : Node(name)
    {
        // 创建静态变换广播器
        tf_broadcaster_ = std::make_shared<tf2_ros::StaticTransformBroadcaster>(this);

        RCLCPP_INFO(this->get_logger(), "Static TF Broadcaster '%s' started!", name.c_str());

        // 发布静态TF变换
        publish_static_tfs();
    }

    void publish_static_tfs()
    {
        // ============================================
        // target_point -> map
        // 平移: (5, 3, 0)
        // 旋转: 绕Z轴60度，即yaw = 60 * PI / 180.0 (0, 0, 60度)
        // ============================================

        geometry_msgs::msg::TransformStamped transform_target;  // 定义变换消息
        transform_target.header.stamp = this->get_clock()->now();  // 设置时间戳
        transform_target.header.frame_id = "map";  // 设置父坐标系
        transform_target.child_frame_id = "target_point";  // 设置子坐标系

        // 设置平移向量 (translation)
        transform_target.transform.translation.x = 5.0;  // 子坐标系在父坐标系中的X偏移
        transform_target.transform.translation.y = 3.0;  // 子坐标系在父坐标系中的Y偏移
        transform_target.transform.translation.z = 0.0;  // 子坐标系在父坐标系中的Z偏移

        // 设置旋转四元数 (rotation)
        tf2::Quaternion q_target;  // 定义四元数
        q_target.setRPY(0.0, 0.0, 60.0 * M_PI / 180.0);  // 计算四元数，绕Z轴60度
        transform_target.transform.rotation = tf2::toMsg(q_target);  // 转换为Quaternion消息

        // 发布变换
        tf_broadcaster_->sendTransform(transform_target);
        // 输出日志信息，显示发布的TF变换参数
        // 注意：TransformStamped没有.c_str()方法，需要分别输出各个字段
        RCLCPP_INFO(this->get_logger(), "Published TF: target_point -> map");
        RCLCPP_INFO(this->get_logger(), "  Translation: x=%.2f, y=%.2f, z=%.2f",
                transform_target.transform.translation.x,
                transform_target.transform.translation.y,
                transform_target.transform.translation.z);
        RCLCPP_INFO(this->get_logger(), "  Rotation: x=%.2f, y=%.2f, z=%.2f, w=%.2f",
                transform_target.transform.rotation.x,
                transform_target.transform.rotation.y,
                transform_target.transform.rotation.z,
                transform_target.transform.rotation.w);

       
    }
};

int main(int argc, char* argv[])
{
    // 初始化ROS2
    rclcpp::init(argc, argv);

    // 创建节点并运行
    auto node = std::make_shared<StaticTFBroadcaster>("static_tf_broadcaster");

    // 使用spin保持节点运行
    rclcpp::spin(node);

    // 关闭ROS2
    rclcpp::shutdown();

    return 0;
}
