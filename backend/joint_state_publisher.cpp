#include "backend/joint_state_publisher.hpp"

#include <chrono>
#include <vector>

namespace backend {

JointStatePublisher::JointStatePublisher(QObject* parent)
    : QObject(parent),
      rclcpp::Node("meldog_joint_state_publisher")
{
    const std::vector<std::string> defaultJoints = {
        "LFT_joint", "LFH_joint", "LFK_joint",
        "RFT_joint", "RFH_joint", "RFK_joint",
        "LRT_joint", "LRH_joint", "LRK_joint",
        "RRT_joint", "RRH_joint", "RRK_joint"
    };

    for (const auto& name : defaultJoints) {
        jointPositions_[name] = 0.0;
    }

    jointPub_ = this->create_publisher<sensor_msgs::msg::JointState>("/joint_states", 10);

    publishTimer_ = this->create_wall_timer(
        std::chrono::milliseconds(20),
        [this]() { publishJointStates(); }
    );
}

void JointStatePublisher::setJointPosition(const QString& jointName, double position)
{
    std::lock_guard<std::mutex> lock(mutex_);
    jointPositions_[jointName.toStdString()] = position;
}

double JointStatePublisher::getJointPosition(const QString& jointName) const
{
    std::lock_guard<std::mutex> lock(mutex_);
    const auto it = jointPositions_.find(jointName.toStdString());
    if (it != jointPositions_.end()) {
        return it->second;
    }
    return 0.0;
}

void JointStatePublisher::resetAllJoints()
{
    std::lock_guard<std::mutex> lock(mutex_);
    for (auto& [name, pos] : jointPositions_) {
        pos = 0.0;
    }
}

void JointStatePublisher::publishJointStates()
{
    sensor_msgs::msg::JointState msg;
    msg.header.stamp = this->now();

    {
        std::lock_guard<std::mutex> lock(mutex_);
        msg.name.reserve(jointPositions_.size());
        msg.position.reserve(jointPositions_.size());

        for (const auto& [name, pos] : jointPositions_) {
            msg.name.push_back(name);
            msg.position.push_back(pos);
        }
    }

    jointPub_->publish(msg);
}

}  // namespace backend
