#include "rclcpp/rclcpp.hpp"
#include "turtle_control/msg/robot_state.hpp"
#include <random>
#include <chrono>
#include <cmath>

using namespace std::chrono_literals;

class RobotStatePubNode : public rclcpp::Node
{
public:
    RobotStatePubNode() : Node("robot_state_pub_node")
    {
        // 初始化高斯噪声生成器
        gen_ = std::mt19937(rd_());
        noise_dist_ = std::normal_distribution<double>(0.0, 0.05);

        state_pub_ = this->create_publisher<turtle_control::msg::RobotState>("/robot_state", 10);
        timer_ = this->create_wall_timer(100ms, 
            std::bind(&RobotStatePubNode::timer_callback, this));

        // 模拟初始运动状态
        sim_x_ = 0.0;
        sim_y_ = 0.0;
        sim_yaw_ = 0.0;
        sim_linear_v_ = 1.0;
        sim_angular_v_ = 0.5;

        RCLCPP_INFO(this->get_logger(), "状态发布节点启动，频率10Hz，带高斯噪声");
    }

private:
    void timer_callback()
    {
        auto msg = turtle_control::msg::RobotState();
        
        // 每个状态量叠加随机噪声，模拟真实传感器误差
        msg.x = sim_x_ + noise_dist_(gen_);
        msg.y = sim_y_ + noise_dist_(gen_);
        msg.yaw = sim_yaw_ + noise_dist_(gen_);
        msg.linear_v = sim_linear_v_ + noise_dist_(gen_);
        msg.angular_v = sim_angular_v_ + noise_dist_(gen_);

        // 简单运动学更新，模拟圆周运动
        sim_x_ += sim_linear_v_ * cos(sim_yaw_) * 0.1;
        sim_y_ += sim_linear_v_ * sin(sim_yaw_) * 0.1;
        sim_yaw_ += sim_angular_v_ * 0.1;

        state_pub_->publish(msg);
    }

    rclcpp::Publisher<turtle_control::msg::RobotState>::SharedPtr state_pub_;
    rclcpp::TimerBase::SharedPtr timer_;

    std::random_device rd_;
    std::mt19937 gen_;
    std::normal_distribution<double> noise_dist_;

    double sim_x_, sim_y_, sim_yaw_;
    double sim_linear_v_, sim_angular_v_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<RobotStatePubNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
