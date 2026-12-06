#include "rclcpp/rclcpp.hpp"
#include "turtlesim_msgs/msg/pose.hpp"
#include <cmath>

class TurtlePoseSubNode : public rclcpp::Node
{
public:
    TurtlePoseSubNode() : Node("turtle_pose_sub_node")
    {
        // 画圆默认圆心（turtlesim画布范围0~11，中心是5.5）
        center_x_ = 5.5;
        center_y_ = 5.5;
        // 偏离阈值：超过0.3就提示修正
        threshold_ = 0.3;

        pose_sub_ = this->create_subscription<turtlesim_msgs::msg::Pose>(
            "/turtle1/pose", 10,
            std::bind(&TurtlePoseSubNode::pose_callback, this, std::placeholders::_1));
        RCLCPP_INFO(this->get_logger(), "位姿订阅节点启动，偏离圆心%.2f将提示修正", threshold_);
    }
private:
    void pose_callback(const turtlesim_msgs::msg::Pose::SharedPtr msg)
    {
        // 计算当前位置到圆心的直线距离
        double dist = std::sqrt(
            std::pow(msg->x - center_x_, 2) + 
            std::pow(msg->y - center_y_, 2)
        );

        // 打印实时位姿
        RCLCPP_INFO(this->get_logger(),
            "X: %.2f | Y: %.2f | 角度: %.2f rad | 到圆心距离: %.2f",
            msg->x, msg->y, msg->theta, dist);

        // 题目要求：偏离超过阈值，终端提示修正
        if (dist > threshold_) {
            RCLCPP_WARN(this->get_logger(), "⚠️  海龟偏离圆心，需要修正方向！");
        }
    }

    double center_x_;
    double center_y_;
    double threshold_;
    rclcpp::Subscription<turtlesim_msgs::msg::Pose>::SharedPtr pose_sub_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<TurtlePoseSubNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
