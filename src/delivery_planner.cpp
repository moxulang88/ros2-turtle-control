#include <rclcpp/rclcpp.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <turtle_control/srv/delivery_order.hpp>
#include <queue>
#include <cmath>

class DeliveryPlanner : public rclcpp::Node {
public:
    DeliveryPlanner() : Node("delivery_planner_node") {
        declare_parameter("max_speed", 0.5);
        declare_parameter("arrival_threshold", 0.3);

        odom_sub_ = create_subscription<nav_msgs::msg::Odometry>(
            "/odom", 10,
            std::bind(&DeliveryPlanner::odomCallback, this, std::placeholders::_1));
        cmd_vel_pub_ = create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);
        service_ = create_service<turtle_control::srv::DeliveryOrder>(
            "/add_delivery",
            std::bind(&DeliveryPlanner::addDelivery, this,
                      std::placeholders::_1, std::placeholders::_2));
        timer_ = create_wall_timer(std::chrono::milliseconds(50),
                                   std::bind(&DeliveryPlanner::controlLoop, this));

        RCLCPP_INFO(get_logger(), "配送调度节点启动，等待下单");
    }

private:
    void odomCallback(const nav_msgs::msg::Odometry::SharedPtr msg) {
        cur_x_ = msg->pose.pose.position.x;
        cur_y_ = msg->pose.pose.position.y;
        double w = msg->pose.pose.orientation.w;
        double z = msg->pose.pose.orientation.z;
        cur_theta_ = 2.0 * atan2(z, w);
    }

    void addDelivery(const std::shared_ptr<turtle_control::srv::DeliveryOrder::Request> request,
                     std::shared_ptr<turtle_control::srv::DeliveryOrder::Response> response) {
        targets_.push({request->x, request->y});
        response->success = true;
        response->message = "下单成功，配送点已加入队列";
        RCLCPP_INFO(get_logger(), "收到新配送点: (%.2f, %.2f)", request->x, request->y);
    }

    void controlLoop() {
        if (targets_.empty()) {
            geometry_msgs::msg::Twist cmd;
            cmd.linear.x = 0.0;
            cmd.angular.z = 0.0;
            cmd_vel_pub_->publish(cmd);
            return;
        }

        auto target = targets_.front();
        double dx = target.first - cur_x_;
        double dy = target.second - cur_y_;
        double dist = sqrt(dx*dx + dy*dy);
        double target_yaw = atan2(dy, dx);
        double yaw_err = target_yaw - cur_theta_;
        while (yaw_err > M_PI) yaw_err -= 2*M_PI;
        while (yaw_err < -M_PI) yaw_err += 2*M_PI;

        double max_speed = get_parameter("max_speed").as_double();
        double threshold = get_parameter("arrival_threshold").as_double();

        geometry_msgs::msg::Twist cmd;
        if (fabs(yaw_err) > 0.1) {
            cmd.linear.x = 0.0;
            cmd.angular.z = std::clamp(2.0 * yaw_err, -1.0, 1.0);
        } else {
            cmd.linear.x = max_speed;
            cmd.angular.z = 0.5 * yaw_err;
        }
        cmd_vel_pub_->publish(cmd);

        RCLCPP_INFO(get_logger(), "前往目标 | 距离: %.2fm | 线速: %.2fm/s | 角速: %.2frad/s",
                    dist, cmd.linear.x, cmd.angular.z);

        if (dist < threshold) {
            RCLCPP_INFO(get_logger(), "✅ 抵达配送点(%.2f, %.2f)，已签收", target.first, target.second);
            targets_.pop();
        }
    }

    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_pub_;
    rclcpp::Service<turtle_control::srv::DeliveryOrder>::SharedPtr service_;
    rclcpp::TimerBase::SharedPtr timer_;
    std::queue<std::pair<double, double>> targets_;
    double cur_x_ = 0.0, cur_y_ = 0.0, cur_theta_ = 0.0;
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<DeliveryPlanner>());
    rclcpp::shutdown();
    return 0;
}
