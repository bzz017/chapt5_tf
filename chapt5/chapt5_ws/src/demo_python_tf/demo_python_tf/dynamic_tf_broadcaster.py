import rclpy
from rclpy.node import Node
from tf2_ros import TransformBroadcaster, TransformListener, Buffer  # 引入变换广播器，变换监听器，缓冲区
from geometry_msgs.msg import TransformStamped, PointStamped  # 引入变换消息，点消息
from tf_transformations import quaternion_from_euler  # 欧拉角用于计算四元数
import math


class DynamicTfBroadcaster(Node):
    def __init__(self, node_name):
        super().__init__(node_name)
        self.dynamic_broadcaster = TransformBroadcaster(self)  # 创建动态变换广播器
        self.get_logger().info(f"Dynamic TF Broadcaster '{node_name}' started!")
        self.publish_dynamic_tfs()
        self.create_timer(0.02, self.publish_dynamic_tfs)

    def publish_dynamic_tfs(self):
        # camera_link -> bottle_link
        transform_bottle = TransformStamped()  # 定义变换消息
        transform_bottle.header.stamp = self.get_clock().now().to_msg()  # 设置时间戳
        transform_bottle.header.frame_id = "camera_link"  # 设置父坐标系
        transform_bottle.child_frame_id = "bottle_link"  # 设置子坐标系
        transform_bottle.transform.translation.x = 0.2  # 子坐标系在父坐标系中的位置偏移
        transform_bottle.transform.translation.y = 0.3  # 子坐标系在父坐标系中的位置偏移
        transform_bottle.transform.translation.z = 0.5  # 子坐标系在父坐标系中的位置偏移
        q_bottle = quaternion_from_euler(math.pi, 0.0, 0.0)  # 计算四元数
        transform_bottle.transform.rotation.x = q_bottle[0]  # 子坐标系在父坐标系中的旋转偏移, x轴旋转180度
        transform_bottle.transform.rotation.y = q_bottle[1]  # 子坐标系在父坐标系中的旋转偏移, y轴旋转0度
        transform_bottle.transform.rotation.z = q_bottle[2]  # 子坐标系在父坐标系中的旋转偏移, z轴旋转0度
        transform_bottle.transform.rotation.w = q_bottle[3]  # 子坐标系在父坐标系中的旋转偏移, w轴旋转0度
        self.dynamic_broadcaster.sendTransform(transform_bottle)  # 发布变换
        # 输出日志信息，显示发布的TF变换参数，分别输出位置x,y,z和旋转x,y z,w
        self.get_logger().info(f"Published TF: camera_link -> bottle_link")
        self.get_logger().info(f"  Translation: x={transform_bottle.transform.translation.x:.2f},y={transform_bottle.transform.translation.y:.2f}, z={transform_bottle.transform.translation.z:.2f}")
        self.get_logger().info(f"  Rotation: x={transform_bottle.transform.rotation.x:.2f}, y={transform_bottle.transform.rotation.y:.2f}, z={transform_bottle.transform.rotation.z:.2f}, w={transform_bottle.transform.rotation.w:.2f}")
        
def main():
    rclpy.init()
    node = DynamicTfBroadcaster('dynamic_tf_broadcaster')
    rclpy.spin(node)
    rclpy.shutdown()