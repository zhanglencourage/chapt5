#include "geometry_msgs/msg/transform_stamped.hpp"  // 提供消息接口
#include "rclcpp/rclcpp.hpp"
#include "tf2/LinearMath/Quaternion.h"  // 提供 tf2::Quaternion 类
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"  // 提供消息类型转换函数
#include "tf2_ros/transform_broadcaster.h"  // 提供静态坐标广播器类
#include "chrono"
using namespace std::chrono_literals;

class TFBroadcaster : public rclcpp::Node
{
private:
    std::shared_ptr<tf2_ros::TransformBroadcaster> broadcaster_;
    rclcpp::TimerBase::SharedPtr timer_;
    
public:
    TFBroadcaster() : Node("tf_broadcaster")
    {
        this->broadcaster_ = std::make_shared<tf2_ros::TransformBroadcaster>(this);
        // this->publish_tf();
        timer_ = this->create_wall_timer(100ms,  // 每100毫秒发布一次
            std::bind(&TFBroadcaster::publish_tf, this)
        );
    }

    void publish_tf()
    {
        geometry_msgs::msg::TransformStamped transform;

        
        // 设置变换的时间戳
        transform.header.stamp = this->get_clock()->now();

        // 设置父坐标系和子坐标系
        transform.header.frame_id = "map";
        transform.child_frame_id = "base_link";
        
        // 设置平移部分
        transform.transform.translation.x = 2.0;
        transform.transform.translation.y = 3.0;
        transform.transform.translation.z = 0.0;

        // 设置旋转部分（使用四元数表示）
        tf2::Quaternion q;
        q.setRPY(0, 0, 30*M_PI / 180);  
        transform.transform.rotation = tf2::toMsg(q);

        // 发布变换
        broadcaster_->sendTransform(transform);
    }
};

int main(int argc, char* argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<TFBroadcaster>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}