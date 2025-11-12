#pragma once
#include <rclcpp/rclcpp.hpp>
#include <string>
#include <vector>
#include <preprocess.h>

extern std::string lid_topic, imu_topic;

extern int NUM_MAX_ITERATIONS;
extern std::string map_file_path;

extern bool scan_pub_en;
extern bool runtime_pos_log;
extern bool time_sync_en;
extern double time_diff_lidar_to_imu;

extern double filter_size_corner_min, filter_size_surf_min, filter_size_map_min;
extern double cube_len;

// publish 
extern bool path_en, effect_pub_en, map_pub_en, dense_pub_en;
extern bool scan_body_pub_en;
extern bool lio_deskewed;

// mapping
extern float DET_RANGE;
extern double fov_deg, gyr_cov, acc_cov, b_gyr_cov, b_acc_cov;
extern bool extrinsic_est_en;
extern vector<double> extrinT, extrinR;

// pcd save
extern bool pcd_save_en;
extern int pcd_save_interval;
extern std::string world_frame;
extern std::string body_frame;

// extern string root_dir;

// extern shared_ptr<Preprocess> p_pre;

void readParameters(rclcpp::Node::SharedPtr node, shared_ptr<Preprocess> p_pre);