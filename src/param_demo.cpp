#include "rclcpp/rclcpp.hpp"
#include <vector>

class ParamDemoNode : public rclcpp::Node
{
public:
    ParamDemoNode() : Node("param_demo_node")
    {
        // 1. 声明参数并设置默认值
        this->declare_parameter("publish_freq", 10.0);
        this->declare_parameter("max_linear_v", 2.0);
        this->declare_parameter("max_angular_v", 1.0);

        // 读取初始参数值并打印
        double freq = this->get_parameter("publish_freq").as_double();
        double max_linear = this->get_parameter("max_linear_v").as_double();
        double max_angular = this->get_parameter("max_angular_v").as_double();

        RCLCPP_INFO(this->get_logger(), "=== 参数初始值 ===");
        RCLCPP_INFO(this->get_logger(), "发布频率: %.2f Hz", freq);
        RCLCPP_INFO(this->get_logger(), "线速度上限: %.2f m/s", max_linear);
        RCLCPP_INFO(this->get_logger(), "角速度上限: %.2f rad/s", max_angular);

        // 2. 注册参数更新回调，参数被修改时自动触发
        param_callback_handle_ = this->add_on_set_parameters_callback(
            std::bind(&ParamDemoNode::param_update_callback, this, std::placeholders::_1));

        RCLCPP_INFO(this->get_logger(), "参数节点启动，可通过 ros2 param set 动态修改参数");
    }

private:
    // 参数更新回调函数：参数被修改后打印新值
    rcl_interfaces::msg::SetParametersResult param_update_callback(
        const std::vector<rclcpp::Parameter> & parameters)
    {
        rcl_interfaces::msg::SetParametersResult result;
        result.successful = true;

        for (const auto & param : parameters) {
            if (param.get_name() == "publish_freq") {
                RCLCPP_WARN(this->get_logger(), 
                    "⚠️  参数更新：发布频率 改为 %.2f Hz", param.as_double());
            }
            else if (param.get_name() == "max_linear_v") {
                RCLCPP_WARN(this->get_logger(), 
                    "⚠️  参数更新：线速度上限 改为 %.2f m/s", param.as_double());
            }
            else if (param.get_name() == "max_angular_v") {
                RCLCPP_WARN(this->get_logger(), 
                    "⚠️  参数更新：角速度上限 改为 %.2f rad/s", param.as_double());
            }
        }
        return result;
    }

    rclcpp::node_interfaces::OnSetParametersCallbackHandle::SharedPtr param_callback_handle_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<ParamDemoNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
