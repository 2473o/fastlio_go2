rm -rf build install log

. $HOME/ros2_ws/install/setup.bash

. $HOME/unitree/unitree_ros2/install/setup.bash

# /home/alex/unitree/gazebo_sim/3rdparty/pcl/install/include/pcl-1.15
export SIM_3RDPARTY_DIR=$HOME/unitree/gazebo_sim/3rdparty
export osqp_ROOT=$SIM_3RDPARTY_DIR/osqp/install
export osqp_DIR=$osqp_ROOT/share/osqp

export PCL_ROOT=$SIM_3RDPARTY_DIR/pcl/install
export PCL_DIR=$PCL_ROOT/share/pcl-1.15
export PCL_INCLUDE_DIRS=$PCL_ROOT/include/pcl-1.15

export Sophus_ROOT=$SIM_3RDPARTY_DIR/Sophus
export Sophus_DIR=$Sophus_ROOT/share/sophus/cmake
export Sophus_INCLUDE_DIRS=$Sophus_ROOT/include

ROOT_DIR=$(cd $(dirname "$0"); pwd)

colcon build --symlink-install --merge-install --base-paths $ROOT_DIR/src \
 --cmake-clean-first \
 --cmake-args \
 -GNinja \
 -DCMAKE_CXX_COMPILER_LAUNCHER=ccache
