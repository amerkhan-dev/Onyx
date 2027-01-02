# ROS 2 workspace (laptop, Python)

Planned: ROS 2 nodes that run on the laptop and talk to the robot over USB.
`robot_brain` is an empty package for now, with no nodes yet.

Needs ROS 2 Lyrical on Ubuntu 26.04. From this folder:

```sh
source /opt/ros/lyrical/setup.bash
colcon build --symlink-install
source install/setup.bash
colcon test && colcon test-result --verbose
```
