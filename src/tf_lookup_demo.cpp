#include "rclcpp/rclcpp.hpp"
#include "tf2_ros/transform_listener.h"
#include "tf2_ros/buffer.h"
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"
#include "geometry_msgs/msg/point_stamped.hpp"
#include <chrono>

using namespace std::chrono_literals;

class TfLookupDemoNode : public rclcpp::Node
{
public:
    TfLookupDemoNode() : Node("tf_lookup_demo_node")
    {
        tf_buffer_ = std::make_unique<tf2_ros::Buffer>(this->get_clock());
        tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);

        timer_ = this->create_wall_timer(500ms, 
            std::bind(&TfLookupDemoNode::timer_callback, this));

        RCLCPP_INFO(this->get_logger(), "TF查询节点启动，查询 lidar -> base_link 变换");
    }

private:
    void timer_callback()
    {
        // 定义雷达坐标系下的一个点：雷达正前方1米处
        geometry_msgs::msg::PointStamped point_lidar;
        point_lidar.header.stamp = this->now();
        point_lidar.header.frame_id = "lidar";
        point_lidar.point.x = 1.0;
        point_lidar.point.y = 0.0;
        point_lidar.point.z = 0.0;

        try {
            // 等待变换可用，最多超时等待1秒，避免直接崩溃
            if (tf_buffer_->canTransform("base_link", "lidar", tf2::TimePointZero, 1s)) {
                geometry_msgs::msg::PointStamped point_base;
                point_base = tf_buffer_->transform(point_lidar, "base_link");

                RCLCPP_INFO(this->get_logger(),
                    "雷达点(%.2f, %.2f, %.2f) 变换到base_link: (%.2f, %.2f, %.2f)",
                    point_lidar.point.x, point_lidar.point.y, point_lidar.point.z,
                    point_base.point.x, point_base.point.y, point_base.point.z);
            } else {
                RCLCPP_WARN(this->get_logger(), "变换暂不可用，等待中...");
            }
        } catch (const tf2::TransformException & ex) {
            RCLCPP_ERROR(this->get_logger(), "TF查询异常: %s", ex.what());
        }
    }

    std::unique_ptr<tf2_ros::Buffer> tf_buffer_;
    std::shared_ptr<tf2_ros::TransformListener> tf_listener_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<TfLookupDemoNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
