import rclpy
from rclpy.node import Node
from tf2_ros import TransformBroadcaster, TransformListener, Buffer  # 引入变换广播器，变换监听器，缓冲区
from geometry_msgs.msg import TransformStamped, PointStamped  # 引入变换消息，点消息
from tf_transformations import quaternion_from_euler  # 欧拉角用于计算四元数
from tf_transformations import euler_from_quaternion  # 四元数转换欧拉角
import math


class Tf_Listener(Node):
    def __init__(self, node_name):
        super().__init__(node_name)
        self.tf_buffer = Buffer()  # 创建TF缓冲区
        self.tf_listener = TransformListener(self.tf_buffer, self)  # 创建变换监听器，关联缓冲区
        self.get_logger().info(f"TF Listener '{node_name}' started!")
        self.create_timer(1.0, self.get_transform)

    def get_transform(self):
        """
        实时查询坐标变换关系
        """
        try:    
            listener_result = self.tf_buffer.lookup_transform('base_link', 'bottle_link', rclpy.time.Time(), timeout=rclpy.duration.Duration(seconds=1.0))
            self.get_logger().info(f"平移: {listener_result.transform.translation}")
            self.get_logger().info(f"旋转: {listener_result.transform.rotation}")
            q = listener_result.transform.rotation
            roll, pitch, yaw = euler_from_quaternion([q.x, q.y, q.z, q.w])
            self.get_logger().info(f"欧拉角: {roll}, {pitch}, {yaw}")
        except Exception as e:
            self.get_logger().error(f"Error: {e}")
            
def main():
    rclpy.init()
    node =Tf_Listener('tf_listener')
    rclpy.spin(node)
    rclpy.shutdown()