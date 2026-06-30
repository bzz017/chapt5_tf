#include <memory> 
#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <tf2/LinearMath/Quaternion.hpp>
#include <tf2/utils.hpp>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2/LinearMath/Matrix3x3.h>  // 四元数转欧拉角
#include <tf2_ros/transform_listener.h>
#include <tf2_ros/buffer.h>
#include <chrono>

using namespace std::chrono_literals;

class TfListenerNode : public rclcpp::Node
{
    std::shared_ptr<tf2_ros::TransformListener> tf_listener_;  // 监听器TF监听器指针，用于监听动态坐标系变换
    rclcpp::TimerBase::SharedPtr timer_;  // 定时器指针，用于定时查询TF变换（10Hz）
    std::shared_ptr<tf2_ros::Buffer> tf_buffer_;  // TF2缓冲区对象，用于存储变换信息

public:
    TfListenerNode(const std::string& name) : Node(name)
    {
        this->tf_buffer_ = std::make_shared<tf2_ros::Buffer>(this->get_clock());
        this->tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*this->tf_buffer_, this);

        RCLCPP_INFO(this->get_logger(), "TfListenerNode '%s' started!", name.c_str());

        timer_ = this->create_wall_timer(1s, [this]() {
            try {
                    const auto listener_result = this->tf_buffer_->lookupTransform(
                    "base_link", "target_point", 
                    this->get_clock()->now(), rclcpp::Duration::from_seconds(1.0f));

                    tf2::Quaternion q(
                        listener_result.transform.rotation.x,
                        listener_result.transform.rotation.y,
                        listener_result.transform.rotation.z,
                        listener_result.transform.rotation.w
                    );
                    double roll, pitch, yaw;  // 用于四元数转欧拉角
                    tf2::Matrix3x3 m(q);
                    m.getRPY(roll, pitch, yaw);
                    RCLCPP_INFO(this->get_logger(),"平移: x=%.2f, y=%.2f, z=%.2f",
                        listener_result.transform.translation.x,
                        listener_result.transform.translation.y,
                        listener_result.transform.translation.z);
                    RCLCPP_INFO(this->get_logger(), "欧拉角: roll=%.2f, pitch=%.2f, yaw=%.2f" , roll, pitch, yaw);

            } catch (const std::exception& e) {
                RCLCPP_ERROR(this->get_logger(), "Error: %s", e.what());
            }
        });
    }
};

int main(int argc, char* argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<TfListenerNode>("tf_listener");
    RCLCPP_INFO(node->get_logger(), "TF Listener started!");
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}