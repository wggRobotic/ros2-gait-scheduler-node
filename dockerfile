# Basis: ROS2 Base Image (z.B. basierend auf ros:jazzy)
FROM ros:jazzy

# Installiere Git
RUN apt-get update && apt-get install -y \
    git \
    ros-jazzy-rmw-cyclonedds-cpp && \
    rm -rf /var/lib/apt/lists/*

# Setze das Arbeitsverzeichnis im Container
WORKDIR /ros2_ws/src


COPY . /ros2_ws/src/ros2-gait-scheduler-node

# Wechsel in das übergeordnete Verzeichnis und baue den ROS2 Workspace
SHELL ["/bin/bash", "-c"]

WORKDIR /ros2_ws
RUN . /opt/ros/jazzy/setup.bash && colcon build --symlink-install

# Sourcen der ROS2-Umgebung und Start des gewünschten Nodes
CMD ["bash", "-c", "source /opt/ros/jazzy/setup.bash && source install/setup.bash && ros2 run gait_scheduler gait_scheduler_node"]
