// Copyright 2016 Open Source Robotics Foundation, Inc.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include <atomic>
#include <chrono>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <utility>

#include "lifecycle_msgs/msg/transition.hpp"
#include "rclcpp/publisher.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_lifecycle/lifecycle_node.hpp"
#include "rclcpp_lifecycle/lifecycle_publisher.hpp"
#include "rcutils/logging_macros.h"
#include "std_msgs/msg/string.hpp"

using namespace std::chrono_literals;
typedef rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn CReturn;

class LidarNode : public rclcpp_lifecycle::LifecycleNode {
  public:
  /// LidarNode constructor
  explicit LidarNode(const std::string &node_name, bool intra_process_comms = false)
      : rclcpp_lifecycle::LifecycleNode(node_name, rclcpp::NodeOptions().use_intra_process_comms(intra_process_comms)) {
    this->declare_parameter("ip", "127.0.0.1");
    this->declare_parameter("port", 8888);
  }

  virtual CReturn on_configure(const rclcpp_lifecycle::State &) {
    RCLCPP_INFO(this->get_logger(), "on_configure() is called.");
    pub_ = this->create_publisher<std_msgs::msg::String>("lifecycle_chatter", 10);
    timer_ = this->create_wall_timer(2s, std::bind(&LidarNode::publish, this));

    RCLCPP_INFO(this->get_logger(), "read config file , get ip,port... params");
    this->ip_ = this->get_parameter("ip").as_string();
    this->port_ = this->get_parameter("port").as_int();

    RCLCPP_INFO(this->get_logger(), "load params ip:%s , port:%d ", ip_.c_str(), port_);

    return CReturn::SUCCESS;
  }

  virtual CReturn on_activate(const rclcpp_lifecycle::State &state) {
    RCLCPP_INFO(this->get_logger(), "on_activate() is called.");

    RCLCPP_INFO(this->get_logger(), "connect lidar at %s:%d", ip_.c_str(), port_);

    std::this_thread::sleep_for(2s);
    bool is_connected = true;

    if (!is_connected) {
      RCLCPP_ERROR(this->get_logger(), "lidar connect failed !!!");
      return CReturn::FAILURE;
    }

    RCLCPP_INFO(this->get_logger(), "lidar connect success .");
    // LifecycleNode::on_activate(state);
    this->is_activated_ = true;
    return CReturn::SUCCESS;
  }

  virtual CReturn on_deactivate(const rclcpp_lifecycle::State &state) {
    RCLCPP_INFO(this->get_logger(), "on_deactivate() is called.");
    LifecycleNode::on_deactivate(state);

    RCLCPP_INFO(this->get_logger(), "disconnect lidar  ");

    std::this_thread::sleep_for(1s);
    this->is_activated_ = false;

    return CReturn::SUCCESS;
  }

  virtual CReturn on_cleanup(const rclcpp_lifecycle::State &) {
    timer_.reset();
    pub_.reset();

    RCLCPP_INFO(this->get_logger(), "on cleanup is called.");

    return CReturn::SUCCESS;
  }

  virtual CReturn on_shutdown(const rclcpp_lifecycle::State &state) {
    RCLCPP_INFO(this->get_logger(), "on shutdown is called from state %s.", state.label().c_str());

    if (this->is_activated_.load()) {
      on_deactivate(state);
    }

    return CReturn::SUCCESS;
  }

  virtual CReturn on_error(const rclcpp_lifecycle::State &state) {
    RCLCPP_INFO(this->get_logger(), "on_error is called from state %s.", state.label().c_str());

    RCLCPP_INFO(this->get_logger(), "handle error");

    return CReturn::SUCCESS;
  }

  private:
  /// Callback for walltimer in order to publish the message.
  void publish() {
    // Print the current state for demo purposes
    if (this->is_activated_.load()) {
      auto msg = std::make_unique<std_msgs::msg::String>();
      this->data_cnt_++;
      msg->data = "lidar data #" + std::to_string(data_cnt_.load());

      RCLCPP_INFO(get_logger(), "publish msg : %s", msg->data.c_str());
      pub_->publish(std::move(msg));
    } else {
      RCLCPP_WARN(get_logger(), "lidar is not activated ");
    }
  }

  private:
  std::shared_ptr<rclcpp_lifecycle::LifecyclePublisher<std_msgs::msg::String>> pub_;
  std::shared_ptr<rclcpp::TimerBase> timer_;
  std::atomic<bool> is_activated_ = {false};
  std::atomic<int32_t> data_cnt_ = {0};

  private:  // params
  std::string ip_;
  int port_;
};

int main(int argc, char *argv[]) {
  setvbuf(stdout, NULL, _IONBF, BUFSIZ);

  rclcpp::init(argc, argv);

  rclcpp::executors::SingleThreadedExecutor exe;

  std::shared_ptr<LidarNode> lc_node = std::make_shared<LidarNode>("lidar_node");

  exe.add_node(lc_node->get_node_base_interface());

  exe.spin();

  rclcpp::shutdown();

  return 0;
}