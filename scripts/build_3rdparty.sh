#!/bin/bash


ROOT_DIR=$(cd $(dirname "${BASH_SOURCE[0]}"); pwd)

cJSON_VERSION=1.7.19
gtsam_VERSION=4.2
osqp_VERSION=1.0.0
pcl_VERSION=1.15.1
Livox_SDK2_VERSION=1.2.5
pybind11_VERSION=2.13.6
open3d_VERSION=0.14.1

export cJSON_DIR=$ROOT_DIR/cJSON-1.7.19/lib/cmake/cJSON
export GTSAM_DIR=$ROOT_DIR/gtsam-$gtsam_VERSION/lib/cmake
export OSQP_DIR=$ROOT_DIR/osqp-1.0.0/lib/cmake/osqp

export PCL_ROOT=$ROOT_DIR/pcl-1.15.1
export PCL_DIR=$PCL_ROOT/share/pcl-1.15
export PCL_INCLUDE_DIRS=$PCL_ROOT/include/pcl-1.15

export pybind11_DIR=$ROOT_DIR/pybind11-$pybind11_VERSION/lib/cmake/pybind11

build_package(){
package_name=$1
package_version=$2
shift 2
cmake_args=("$@")

if [ ! -d $ROOT_DIR/src/$package_name-$package_version/build ]; then
    mkdir $ROOT_DIR/src/$package_name-$package_version/build
else
    rm -rf $ROOT_DIR/src/$package_name-$package_version/build/*
fi

cd $ROOT_DIR/src/$package_name-$package_version/build

cmake .. -GNinja \
 -DCMAKE_BUILD_TYPE=Release \
 -DCMAKE_INSTALL_PREFIX=$ROOT_DIR/$package_name-$package_version \
 -DCMAKE_CXX_COMPILER_LAUNCHER=sccache \
 -DCMAKE_C_COMPILER_LAUNCHER=sccache \
  "${cmake_args[@]}"

 ninja && ninja install
}

build_cjson(){
package_name="cJSON"

build_package $package_name $cJSON_VERSION
}

build_gtsam(){
package_name="gtsam"

build_package $package_name $gtsam_VERSION \
    -DGTSAM_USE_SYSTEM_EIGEN=ON
}

build_osqp(){
package_name="osqp"

build_package $package_name $osqp_VERSION
}

build_pcl(){
package_name="pcl"

build_package $package_name $pcl_VERSION \
 -DCMAKE_PREFIX_PATH="$ROOT_DIR/$package_name-$pcl_VERSION" \
 -DcJSON_DIR="$cJSON_DIR"
}

build_livox_sdk(){
package_name="Livox-SDK2"

build_package $package_name $Livox_SDK2_VERSION \
 -DCMAKE_PREFIX_PATH="$ROOT_DIR/$package_name-$Livox_SDK2_VERSION"
}

build_pybind11(){
package_name="pybind11"

build_package $package_name $pybind11_VERSION
}

build_open3d(){
# package_name="open3d"

# build_package $package_name $open3d_VERSION
echo "see: https://github.com/deepglint/FAST_LIO_LOCALIZATION_HUMANOID and download open3d-0.14.1 Baidu Netdisk"
}

case $1 in
"cjson")
    build_cjson
    ;;
"gtsam")
    build_gtsam
    ;;
"osqp")
    export HTTP_PROXY=http://localhost:7890
    export HTTPS_PROXY=http://localhost:7890

    build_osqp

    unset HTTP_PROXY HTTPS_PROXY
    ;;
"pcl")
    build_pcl
    ;;
"livox_sdk2")

    build_livox_sdk
    ;;
"pybind11")
    build_pybind11
    ;;
"open3d")
    build_open3d
    ;;
"all")
    export HTTP_PROXY=http://localhost:7890
    export HTTPS_PROXY=http://localhost:7890
    build_cjson
    build_gtsam
    build_osqp
    build_pcl
    build_livox_sdk
    build_pybind11
    build_open3d
    unset HTTP_PROXY HTTPS_PROXY
    ;;
*)
    echo "Usage:  {cjson|gtsam|osqp|pcl|livox_sdk2|open3d|all}"
    exit 1
esac