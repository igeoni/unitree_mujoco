/**
 * Subscribes to G1 LowState via unitree_sdk2 DDS and republishes IMU data as sensor_msgs/Imu on ROS2.
 *
 * DDS topic:  rt/lowstate  (unitree_hg::msg::dds_::LowState_)
 * ROS2 topic: /g1/imu      (sensor_msgs/Imu)
 *
 * Usage: ros2 run stand_go2 g1_imu_publisher [network_interface]
 *   network_interface: e.g. "lo" for simulation, "eth0" for real robot (default: "lo")
 */

#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/imu.hpp"

#include <unitree/robot/channel/channel_factory.hpp>
#include <unitree/robot/channel/channel_subscriber.hpp>
#include <unitree/idl/hg/LowState_.hpp>

#include <mutex>

using namespace unitree::robot;
using namespace unitree::common;
using LowState = unitree_hg::msg::dds_::LowState_;

class G1ImuPublisher : public rclcpp::Node
{
public:
    G1ImuPublisher() : Node("g1_imu_publisher")
    {
        imu_pub_ = this->create_publisher<sensor_msgs::msg::Imu>("/g1/imu", 10);

        lowstate_sub_ = std::make_shared<ChannelSubscriber<LowState>>("rt/lowstate");
        lowstate_sub_->InitChannel(
            [this](const void *msg) { lowStateCallback(msg); }, 1);

        RCLCPP_INFO(this->get_logger(), "G1 IMU publisher started. Publishing to /g1/imu");
    }

private:
    void lowStateCallback(const void *msg)
    {
        const auto *state = static_cast<const LowState *>(msg);
        const auto &imu = state->imu_state();

        sensor_msgs::msg::Imu imu_msg;
        imu_msg.header.stamp = this->now();
        imu_msg.header.frame_id = "imu_link";

        // quaternion: unitree order [w, x, y, z]
        imu_msg.orientation.w = imu.quaternion()[0];
        imu_msg.orientation.x = imu.quaternion()[1];
        imu_msg.orientation.y = imu.quaternion()[2];
        imu_msg.orientation.z = imu.quaternion()[3];

        imu_msg.angular_velocity.x = imu.gyroscope()[0];
        imu_msg.angular_velocity.y = imu.gyroscope()[1];
        imu_msg.angular_velocity.z = imu.gyroscope()[2];

        imu_msg.linear_acceleration.x = imu.accelerometer()[0];
        imu_msg.linear_acceleration.y = imu.accelerometer()[1];
        imu_msg.linear_acceleration.z = imu.accelerometer()[2];

        // -1 means covariance unknown
        imu_msg.orientation_covariance[0] = -1;
        imu_msg.angular_velocity_covariance[0] = -1;
        imu_msg.linear_acceleration_covariance[0] = -1;

        imu_pub_->publish(imu_msg);
    }

    rclcpp::Publisher<sensor_msgs::msg::Imu>::SharedPtr imu_pub_;
    std::shared_ptr<ChannelSubscriber<LowState>> lowstate_sub_;
};

int main(int argc, char **argv)
{
    std::string interface = "lo";
    if (argc > 1) {
        interface = argv[1];
    }

    // Initialize unitree_sdk2 DDS (domain 0, interface from arg)
    ChannelFactory::Instance()->Init(0, interface);

    rclcpp::init(argc, argv);
    auto node = std::make_shared<G1ImuPublisher>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
