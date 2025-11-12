# FAST-LIO2 for Unitree go2

## TODO list

- `NO EFFECT POINT!` 后odom起飞, 有效点太少

- ~~参考[autonomy_stack_go2#imu-calibration](https://github.com/jizhang-cmu/autonomy_stack_go2/blob/foxy-humble/README.md#imu-calibration)内容 使用雷达自带IMU~~

## 准备

### 1. deb package

> 注意: 当前pcl版本为1.15,  可以使用1.12 (humble ubuntu 22.04源)

```shell
sudo apt install -y \
    ros-humble-pcl-ros \
    ros-humble-rmw-cyclonedds-cpp \
    ros-humble-rosidl-generator-dds-idl \
    libyaml-cpp-dev
```

### 2. 从源码编译PCL

编译cJSON

```shell
mkdir 3rdparty && cd 3rdparty
git clone https://github.com/DaveGamble/cJSON.git # or download source package
cd cJSON
mkdir build && cd build
cmake .. -DCMAKE_INSTALL_PREFIX=../install -DCMAKE_BUILD_TYPE=Release -GNinja
ninja
ninja install

```

```shell
mkdir 3rdparty && cd 3rdparty
git clone https://github.com/PointCloudLibrary/pcl.git # or download source package
cd pcl
mkdir build && cd build
cmake .. -DCMAKE_INSTALL_PREFIX=../install -DCMAKE_BUILD_TYPE=Release -GNinja
ninja
ninja install
```
