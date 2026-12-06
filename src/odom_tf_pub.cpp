#include "rclcpp/rclcpp.hpp"
#include "tf2_ros/transform_broadcaster.h"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include <chrono>
#include <cmath>

using namespace std::chrono_literals;

// 手动实现欧拉角转四元数（绕Z轴旋转yaw）
static void euler_to_quaternion(double yaw, double &qx, double &qy, double &qz, double &qw)
{
    double half_yaw = yaw * 0.5;
    qx = 0.0;
    qy = 0.0;
    qz = sin(half_yaw);
    qw = cos(half_yaw);
}

class OdomTfPubNode : public rclcpp::Node
{
public:
    OdomTfPubNode() : Node("odom_tf_pub_node")
    {
        tf_broadcaster_ = std::make_shared<tf2_ros::TransformBroadcaster>(this);
        timer_ = this->create_wall_timer(100ms, 
            std::bind(&OdomTfPubNode::timer_callback, this));
        
        x_ = 0.0;
        y_ = 0.0;
        yaw_ = 0.0;
        radius_ = 2.0;
        angular_speed_ = 0.2;
        t_ = 0.0;

        RCLCPP_INFO(this->get_logger(), "动态TF发布节点启动，odom -> base_link");
    }

private:
    void timer_callback()
    {
        t_ += 0.1;
        x_ = radius_ * cos(angular_speed_ * t_);
        y_ = radius_ * sin(angular_speed_ * t_);
        yaw_ = angular_speed_ * t_ + M_PI / 2.0;

        geometry_msgs::msg::TransformStamped tf;
        tf.header.stamp = this->now();
        tf.header.frame_id = "odom";
        tf.child_frame_id = "base_link";

        tf.transform.translation.x = x_;
        tf.transform.translation.y = y_;
        tf.transform.translation.z = 0.0;

        double qx, qy, qz, qw;
        euler_to_quaternion(yaw_, qx, qy, qz, qw);
        tf.transform.rotation.x = qx;
        tf.transform.rotation.y = qy;
        tf.transform.rotation.z = qz;
        tf.transform.rotation.w = qw;

        tf_broadcaster_->sendTransform(tf);
    }

    std::shared_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;
    rclcpp::TimerBase::SharedPtr timer_;

    double x_, y_, yaw_;
    double radius_, angular_speed_, t_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<OdomTfPubNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
