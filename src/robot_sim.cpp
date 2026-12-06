#include <rclcpp/rclcpp.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <tf2_ros/transform_broadcaster.h>
#include <visualization_msgs/msg/marker.hpp>
#include <cmath>

class RobotSim : public rclcpp::Node {
public:
    RobotSim() : Node("robot_sim"), x_(0.0), y_(0.0), theta_(0.0), v_(0.0), w_(0.0) {
        odom_pub_ = create_publisher<nav_msgs::msg::Odometry>("/odom", 10);
        marker_pub_ = create_publisher<visualization_msgs::msg::Marker>("/robot_marker", 10);
        cmd_vel_sub_ = create_subscription<geometry_msgs::msg::Twist>(
            "/cmd_vel", 10,
            std::bind(&RobotSim::cmdVelCallback, this, std::placeholders::_1));
        tf_broadcaster_ = std::make_shared<tf2_ros::TransformBroadcaster>(*this);
        timer_ = create_wall_timer(std::chrono::milliseconds(50),
                                   std::bind(&RobotSim::update, this));
        RCLCPP_INFO(get_logger(), "小车仿真节点启动，发布odom、TF、可视化Marker");
    }

private:
    void cmdVelCallback(const geometry_msgs::msg::Twist::SharedPtr msg) {
        v_ = msg->linear.x;
        w_ = msg->angular.z;
    }

    void update() {
        double dt = 0.05;
        theta_ += w_ * dt;
        x_ += v_ * cos(theta_) * dt;
        y_ += v_ * sin(theta_) * dt;

        // 发布里程计
        nav_msgs::msg::Odometry odom;
        odom.header.stamp = now();
        odom.header.frame_id = "odom";
        odom.child_frame_id = "base_link";
        odom.pose.pose.position.x = x_;
        odom.pose.pose.position.y = y_;
        odom.twist.twist.linear.x = v_;
        odom.twist.twist.angular.z = w_;
        odom_pub_->publish(odom);

        // 发布坐标变换
        geometry_msgs::msg::TransformStamped t;
        t.header.stamp = now();
        t.header.frame_id = "odom";
        t.child_frame_id = "base_link";
        t.transform.translation.x = x_;
        t.transform.translation.y = y_;
        t.transform.rotation.z = sin(theta_/2);
        t.transform.rotation.w = cos(theta_/2);
        tf_broadcaster_->sendTransform(t);

        // 发布小车可视化Marker
        visualization_msgs::msg::Marker marker;
        marker.header.frame_id = "base_link";
        marker.header.stamp = now();
        marker.type = visualization_msgs::msg::Marker::CUBE;
        marker.action = visualization_msgs::msg::Marker::ADD;
        marker.scale.x = 0.4;
        marker.scale.y = 0.3;
        marker.scale.z = 0.15;
        marker.color.r = 0.2f;
        marker.color.g = 0.4f;
        marker.color.b = 0.8f;
        marker.color.a = 1.0f;
        marker_pub_->publish(marker);
    }

    rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr odom_pub_;
    rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr marker_pub_;
    rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_sub_;
    std::shared_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;
    rclcpp::TimerBase::SharedPtr timer_;
    double x_, y_, theta_, v_, w_;
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<RobotSim>());
    rclcpp::shutdown();
    return 0;
}
