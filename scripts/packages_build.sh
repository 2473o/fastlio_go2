ROOT_DIR=$(cd $(dirname "${BASH_SOURCE[0]}"); pwd)

. $ROOT_DIR/gazebo_sim.sh

rm log -rf
packages=$1
cd $ROOT_DIR
RUSTC_WRAPPER=sccache && \
colcon build --symlink-install --merge-install --packages-select $packages \
 --cmake-clean-cache \
 --cmake-args \
 -DCMAKE_BUILD_TYPE=Release \
 -DCMAKE_CXX_COMPILER_LAUNCHER=sccache \
 -DCMAKE_C_COMPILER_LAUNCHER=sccache
