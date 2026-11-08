#include "gait_scheduler/advanced_gait.hpp"
#include <cmath>
#include <gait_scheduler/gait.hpp>
#include <gait_scheduler/advanced_gait.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <quadruped_interfaces/srv/check_float.hpp>
#include <rclcpp/logging.hpp>
#include <rclcpp/rclcpp.hpp>
#include <rclcpp/service.hpp>
#include <std_msgs/msg/float32_multi_array.hpp>

using namespace std::chrono_literals;

class QuadrupedGaitSchedulerNode : public rclcpp::Node {
public:
  QuadrupedGaitSchedulerNode() : Node("quadruped_gait_scheduler_node") {
    cmd_vel_sub = this->create_subscription<geometry_msgs::msg::Twist>(
        "/cmd_vel", 10,
        std::bind(&QuadrupedGaitSchedulerNode::cmdVelCallback, this,
                  std::placeholders::_1));
    cmd_vel_msg = std::make_shared<geometry_msgs::msg::Twist>();

    gait_schedule_pub =
        this->create_publisher<std_msgs::msg::Float32MultiArray>(
            "/gait_schedule", 10);
    gait_schedule_msg = std::make_shared<std_msgs::msg::Float32MultiArray>();

    set_step_height_client =
        this->create_client<quadruped_interfaces::srv::CheckFloat>(
            "set_step_height");

    set_step_width_client =
        this->create_client<quadruped_interfaces::srv::CheckFloat>(
            "set_step_width");

    set_stand_height_client =
        this->create_client<quadruped_interfaces::srv::CheckFloat>(
            "set_stand_height");

    timer = this->create_wall_timer(
        std::chrono::milliseconds(10),
        std::bind(&QuadrupedGaitSchedulerNode::timerCallback, this));
  };

private:
  void cmdVelCallback(const geometry_msgs::msg::Twist::SharedPtr msg) {
    *cmd_vel_msg = *msg;
  }

  void timerCallback() {
    double now =
        this->get_clock()->now().seconds(); // Current ROS time in seconds

    // Example: use fixed gait for now
    Gait advanced_gait = AdvancedGait::make_trot(1.5); // period = 1 second
    // AdvancedGait advanced_gait = AdvancedGait::make_trot(5.0);
    std::vector<float> phase_array;
    for (size_t i = 0; i < 4; ++i) {
      float phase = static_cast<float>(advanced_gait.get_phase(i, now));
      phase_array.push_back(phase);
    }

    if(cmd_vel_msg->linear.x != 0 || cmd_vel_msg->linear.y != 0 || cmd_vel_msg->angular.z !=0){
      gait_schedule_msg->data = phase_array;
    }else{
      gait_schedule_msg->data = {0.25, 0.25, 0.25, 0.25};
    }

    gait_schedule_pub->publish(*gait_schedule_msg);
  }

  rclcpp::TimerBase::SharedPtr timer;
  rclcpp::Publisher<std_msgs::msg::Float32MultiArray>::SharedPtr
      gait_schedule_pub;
  std_msgs::msg::Float32MultiArray::SharedPtr gait_schedule_msg;
  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_sub;
  geometry_msgs::msg::Twist::SharedPtr cmd_vel_msg;
  rclcpp::Client<quadruped_interfaces::srv::CheckFloat>::SharedPtr
      set_step_height_client;
  rclcpp::Client<quadruped_interfaces::srv::CheckFloat>::SharedPtr
      set_step_width_client;
  rclcpp::Client<quadruped_interfaces::srv::CheckFloat>::SharedPtr
      set_stand_height_client;
};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<QuadrupedGaitSchedulerNode>());
  rclcpp::shutdown();
  return 0;
}