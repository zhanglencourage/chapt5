import rclpy
from rclpy.node import Node
from tf2_ros import TransformListener, Buffer
from tf_transformations import euler_from_quaternion # 欧拉角转四元数
import math

class TFBroadcaster(Node):
    def __init__(self):
        super().__init__('tf_broadcaster')
        self.buffer_ = Buffer()
        self.listener_ = TransformListener(self.buffer_, self)
        self.timer_ = self.create_timer(1.0, self.get_transform)  # 每1秒发布一次坐标变换
        
    def get_transform(self):
        try:
            # 从TF树中获取坐标变换
            result = self.buffer_.lookup_transform("base_link", "bottle_link", rclpy.time.Time(seconds=0), rclpy.time.Duration(seconds=1.0))
            transform = result.transform
            self.get_logger().info(f"平移: {transform.translation}")
            self.get_logger().info(f"旋转: {transform.rotation}")
            rotation_euler = euler_from_quaternion([transform.rotation.x, transform.rotation.y, transform.rotation.z, transform.rotation.w])
            self.get_logger().info(f"旋转RPY: {rotation_euler}")
            # # 将四元数转换为欧拉角
            # euler_angles = euler_from_quaternion([transform.rotation.x, transform.rotation.y, transform.rotation.z, transform.rotation.w])
            # self.get_logger().info(f"坐标变换: 平移({transform.translation.x}, {transform.translation.y}, {transform.translation.z}), 旋转(roll={math.degrees(euler_angles[0])}, pitch={math.degrees(euler_angles[1])}, yaw={math.degrees(euler_angles[2])})")
        except Exception as e:
            self.get_logger().error(f"获取坐标变换失败: {e}")

       
      	


def main():
    rclpy.init()
    node =  TFBroadcaster()
    node.get_transform()
    rclpy.spin(node)
    rclpy.shutdown()