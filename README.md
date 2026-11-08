# ROS2 Gait Scheduler Node

Dieses Repository enthält den Code für einen ROS2 Node, der die Gangmuster (Gaits) eines quadrupeden Roboters verwaltet und automatisch zwischen verschiedenen Modi wechselt.

## Content and Objective

- **Gait management:** Planning and switching between different gait patterns.
- **Automation:** Dynamic adjustment of movement sequences based on control commands and state data.
- **Educational content:** Explaining the fundamentals of motion planning and pattern recognition in robotics.

## Background Knowledge

- **Gait:** Definition and examples (e.g., walking, trotting) in legged robotics.
- **Planning:** How and why gait patterns are controlled over time.
- **ROS2 communication:** Passing control commands to downstream nodes (e.g., the trajectory planner).

## Prerequisites

- Basic understanding of ROS2 nodes and topics.
- Basic knowledge of movement sequences in robots.
- Interest in planning and controlling complex robotic systems.

## Structure of the Code

- **Input:** Receiving control commands (e.g., via Twist messages).
- **Planning:** Selecting and adapting the appropriate gait mode.
- **Output:** Publishing the current gait plan to the trajectory planner.

## How do I build and start the container?

1. Clone the repository:
   ```bash
   git clone --recurse-submodules https://github.com/wggRobotic/ros2-gait-scheduler-node.git
   cd ros2-gait-scheduler-node
2. Build the Docker image:
   ```bash
   docker build -t ros2-gait-scheduler-node .
3. Start the container:
   ```bash
   docker run --rm ros2-gait-scheduler-node