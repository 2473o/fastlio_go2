# rm -rf build install log

. $HOME/ros2_ws/install/setup.bash

. $HOME/unitree/unitree_ros2/install/setup.bash

ROOT_DIR=$(cd $(dirname "$0"); pwd)

colcon build --symlink-install --merge-install --base-paths $ROOT_DIR/FAST_LIO \
 --cmake-args \
 -GNinja \
 -DCMAKE_CXX_COMPILER_LAUNCHER=ccache
