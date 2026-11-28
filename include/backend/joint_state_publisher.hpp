#pragma once

#include <QObject>
#include <QString>

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/joint_state.hpp>

#include <map>
#include <mutex>
#include <string>

namespace backend {

class JointStatePublisher final : public QObject, public rclcpp::Node {
    Q_OBJECT

public:
    explicit JointStatePublisher(QObject* parent = nullptr);
    ~JointStatePublisher() override = default;

    Q_INVOKABLE void setJointPosition(const QString& jointName, double position);
    Q_INVOKABLE double getJointPosition(const QString& jointName) const;
    Q_INVOKABLE void resetAllJoints();

private:
    void publishJointStates();

    mutable std::mutex mutex_;
    std::map<std::string, double> jointPositions_;

    rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr jointPub_;
    rclcpp::TimerBase::SharedPtr publishTimer_;
};

}  // namespace backend
