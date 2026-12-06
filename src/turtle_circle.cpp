#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include <chrono>

using namespace std::chrono_literals;

class TurtleCircleNode : public rclcpp::Node
{
public:
    TurtleCircleNode() : Node("turtle_circle_node")
    {
        // 声明参数，默认值保留原来的配置
        this->declare_parameter("publish_freq", 10.0);
        this->declare_parameter("linear_v", 1.0);
        this->declare_parameter("angular_v", 1.0);

        // 读取参数值
        double freq = this->get_parameter("publish_freq").as_double();
        double linear = this->get_parameter("linear_v").as_double();
        double angular = this->get_parameter("angular_v").as_double();

        // 计算定时器周期（毫秒）
        int period_ms = static_cast<int>(1000.0 / freq);

        vel_pub_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(period_ms),
            std::bind(&TurtleCircleNode::timer_callback, this));

        // 缓存速度值
        cmd_vel_.linear.x = linear;
        cmd_vel_.angular.z = angular;

        RCLCPP_INFO(this->get_logger(), 
            "画圆节点启动 | 频率: %.2f Hz | 线速度: %.2f | 角速度: %.2f",
            freq, linear, angular);
    }

private:
    void timer_callback()
    {
        vel_pub_->publish(cmd_vel_);
    }

    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr vel_pub_;
    rclcpp::TimerBase::SharedPtr timer_;
    geometry_msgs::msg::Twist cmd_vel_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<TurtleCircleNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
