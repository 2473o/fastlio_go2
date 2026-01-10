rm -rf log
# . $HOME/ros2_ws/install/setup.bash
ROOT_DIR=$(cd $(dirname "${BASH_SOURCE[0]}"); pwd)

. $ROOT_DIR/gazebo_sim.sh

colcon build --symlink-install --merge-install \
 --base-paths \
 $ROOT_DIR/src \
 $ROOT_DIR/rl_sar \
 $ROOT_DIR/fastlio_go2/src \
 $ROOT_DIR/pct-planner \
 $ROOT_DIR/sensor \
 $ROOT_DIR/sim_worlds \
 $ROOT_DIR/slam \
 --cmake-clean-cache \
 --cmake-args \
 -GNinja \
 -DCMAKE_BUILD_TYPE=Release \
 -DCMAKE_CXX_COMPILER_LAUNCHER=sccache \
 -DCMAKE_C_COMPILER_LAUNCHER=sccache
