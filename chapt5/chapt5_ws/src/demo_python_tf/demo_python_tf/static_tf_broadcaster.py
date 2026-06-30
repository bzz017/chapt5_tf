import rclpy
from rclpy.node import Node
from tf2_ros import StaticTransformBroadcaster, TransformListener, Buffer  # 引入静态变换广播器，变换监听器，缓冲区
from geometry_msgs.msg import TransformStamped, PointStamped  # 引入变换消息，点消息
from tf_transformations import quaternion_from_euler  # 欧拉角用于计算四元数
import math


class StaticTfBroadcaster(Node):
    def __init__(self, node_name):
        super().__init__(node_name)
        self.static_broadcaster = StaticTransformBroadcaster(self)  # 创建静态变换广播器
        self.get_logger().info(f"Static TF Broadcaster '{node_name}' started!")
        self.publish_static_tfs()

    def publish_static_tfs(self):
        # base_link -> camera_link
        transform_camera = TransformStamped()  # 定义变换消息
        transform_camera.header.stamp = self.get_clock().now().to_msg()  # 设置时间戳
        transform_camera.header.frame_id = "base_link"  # 设置父坐标系
        transform_camera.child_frame_id = "camera_link"  # 设置子坐标系
        transform_camera.transform.translation.x = 0.5  # 子坐标系在父坐标系中的位置偏移
        transform_camera.transform.translation.y = 0.3  # 子坐标系在父坐标系中的位置偏移
        transform_camera.transform.translation.z = 0.6  # 子坐标系在父坐标系中的位置偏移
        q_camera = quaternion_from_euler(math.pi, 0.0, 0.0)  # 计算四元数
        transform_camera.transform.rotation.x = q_camera[0]  # 子坐标系在父坐标系中的旋转偏移, x轴旋转180度
        transform_camera.transform.rotation.y = q_camera[1]  # 子坐标系在父坐标系中的旋转偏移, y轴旋转0度
        transform_camera.transform.rotation.z = q_camera[2]  # 子坐标系在父坐标系中的旋转偏移, z轴旋转0度
        transform_camera.transform.rotation.w = q_camera[3]  # 子坐标系在父坐标系中的旋转偏移, w轴旋转0度
        self.static_broadcaster.sendTransform(transform_camera)  # 发布变换
        self.get_logger().info(f"Published TF: base_link -> camera_link")

        # camera_link -> bottle_link
        transform_bottle = TransformStamped()
        transform_bottle.header.stamp = self.get_clock().now().to_msg()
        transform_bottle.header.frame_id = "camera_link"
        transform_bottle.child_frame_id = "bottle_link"
        transform_bottle.transform.translation.x = 0.2
        transform_bottle.transform.translation.y = 0.3
        transform_bottle.transform.translation.z = 0.5
        q_bottle = quaternion_from_euler(0.0, 0.0, 0.0)
        transform_bottle.transform.rotation.x = q_bottle[0]
        transform_bottle.transform.rotation.y = q_bottle[1]
        transform_bottle.transform.rotation.z = q_bottle[2]
        transform_bottle.transform.rotation.w = q_bottle[3]
        self.static_broadcaster.sendTransform(transform_bottle)
        self.get_logger().info(f"Published TF: camera_link -> bottle_link")
def main():
    rclpy.init()
    node = StaticTfBroadcaster('static_tf_broadcaster')
    rclpy.spin(node)
    rclpy.shutdown()