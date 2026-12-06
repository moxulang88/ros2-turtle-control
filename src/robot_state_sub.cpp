#include "rclcpp/rclcpp.hpp"
#include "turtle_control/msg/robot_state.hpp"

class RobotStateSubNode : public rclcpp::Node
{
public:
    RobotStateSubNode() : Node("robot_state_sub_node")
    {
        state_sub_ = this->create_subscription<turtle_control::msg::RobotState>(
            "/robot_state", 10,
            std::bind(&RobotStateSubNode::state_callback, this, std::placeholders::_1));
        RCLCPP_INFO(this->get_logger(), "状态订阅节点已启动");
    }

private:
    void state_callback(const turtle_control::msg::RobotState::SharedPtr msg)
    {
        RCLCPP_INFO(this->get_logger(),
            "收到状态 -> X: %.3f | Y: %.3f | 航向: %.3f rad | 线速度: %.3f | 角速度: %.3f",
            msg->x, msg->y, msg->yaw, msg->linear_v, msg->angular_v);
    }

    rclcpp::Subscription<turtle_control::msg::RobotState>::SharedPtr state_sub_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<RobotStateSubNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
