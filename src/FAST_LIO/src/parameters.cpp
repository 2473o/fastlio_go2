#include "parameters.h"

string map_file_path;
string lid_topic, imu_topic;
string world_frame;
string body_frame;

int pcd_save_interval = -1;
int NUM_MAX_ITERATIONS =0;

bool   scan_pub_en = false, dense_pub_en = false, scan_body_pub_en = false;
bool lio_deskewed = true;
bool   runtime_pos_log = false, pcd_save_en = false, time_sync_en = false, extrinsic_est_en = true, path_en = true;
bool effect_pub_en = false, map_pub_en = false;
// string root_dir = ;
float DET_RANGE = 300.0f;

double fov_deg = 0;
double cube_len = 0;
double time_diff_lidar_to_imu = 0.0;
double gyr_cov = 0.1, acc_cov = 0.1, b_gyr_cov = 0.0001, b_acc_cov = 0.0001;
double filter_size_corner_min = 0, filter_size_surf_min = 0, filter_size_map_min = 0;

vector<double> extrinT(3, 0.0);
vector<double> extrinR(9, 0.0);

// shared_ptr<Preprocess> p_pre;

template<typename T>
/**
 * @brief Declare and get a parameter from the ROS2 node.
 * @param node Shared pointer to the ROS2 node.
 * @param name Name of the parameter.
 * @param variable Reference to the variable where the parameter value will be stored.
 * @param default_value Default value to use if the parameter is not set.
 */
void declare_and_get_parameter(rclcpp::Node::SharedPtr node, std::string name, T& variable, const T& default_value) {
    node->declare_parameter<T>(name, default_value);
    node->get_parameter(name, variable);
}

void readParameters(rclcpp::Node::SharedPtr node, shared_ptr<Preprocess> p_pre)
{       
    // p_pre.reset(new Preprocess());
    
    // node->declare_parameter<bool>("publish.path_en", true);
    // node->declare_parameter<bool>("publish.effect_map_en", false);
    // node->declare_parameter<bool>("publish.map_en", false);
    // node->declare_parameter<bool>("publish.scan_publish_en", true);
    // node->declare_parameter<bool>("publish.dense_publish_en", true);
    // node->declare_parameter<bool>("publish.scan_bodyframe_pub_en", true);
    // node->declare_parameter<int>("max_iteration", 4);
    // node->declare_parameter<string>("map_file_path", "");
    // node->declare_parameter<string>("common.lid_topic", "/livox/lidar");
    // node->declare_parameter<string>("common.imu_topic", "/livox/imu");
    // node->declare_parameter<bool>("common.time_sync_en", false);
    // node->declare_parameter<double>("common.time_offset_lidar_to_imu", 0.0);
    // node->declare_parameter<bool>("lio_deskewed", true);
    // node->declare_parameter<double>("filter_size_corner", 0.5);
    // node->declare_parameter<double>("filter_size_surf", 0.5);
    // node->declare_parameter<double>("filter_size_map", 0.5);
    // node->declare_parameter<double>("cube_side_length", 200.);
    // node->declare_parameter<float>("mapping.det_range", 300.);
    // node->declare_parameter<double>("mapping.fov_degree", 180.);
    // node->declare_parameter<double>("mapping.gyr_cov", 0.1);
    // node->declare_parameter<double>("mapping.acc_cov", 0.1);
    // node->declare_parameter<double>("mapping.b_gyr_cov", 0.0001);
    // node->declare_parameter<double>("mapping.b_acc_cov", 0.0001);
    // node->declare_parameter<double>("preprocess.blind", 0.01);
    // node->declare_parameter<int>("preprocess.lidar_type", AVIA);
    // node->declare_parameter<int>("preprocess.scan_line", 16);
    // node->declare_parameter<int>("preprocess.timestamp_unit", US);
    // node->declare_parameter<int>("preprocess.scan_rate", 10);
    // node->declare_parameter<int>("point_filter_num", 2);
    // node->declare_parameter<bool>("feature_extract_enable", false);
    // node->declare_parameter<bool>("runtime_pos_log_enable", false);
    // node->declare_parameter<bool>("mapping.extrinsic_est_en", true);
    // node->declare_parameter<bool>("pcd_save.pcd_save_en", false);
    // node->declare_parameter<int>("pcd_save.interval", -1);
    // node->declare_parameter<vector<double>>("mapping.extrinsic_T", vector<double>());
    // node->declare_parameter<vector<double>>("mapping.extrinsic_R", vector<double>());


    // node->get_parameter_or<string>("common.lid_topic", lid_topic, "/livox/lidar");
    // node->get_parameter_or<string>("common.imu_topic", imu_topic,"/livox/imu");
    // node->get_parameter_or<bool>("common.lio_deskewed", lio_deskewed, true);
    // node->get_parameter_or<bool>("common.time_sync_en", time_sync_en, false);
    // node->get_parameter_or<double>("common.time_offset_lidar_to_imu", time_diff_lidar_to_imu, 0.0);
    declare_and_get_parameter<std::string>(node, "common.lid_topic", lid_topic, "/livox/lidar");
    declare_and_get_parameter<std::string>(node, "common.imu_topic", imu_topic, "/livox/imu");
    declare_and_get_parameter<std::string>(node, "common.world_frame", world_frame, "map");
    declare_and_get_parameter<std::string>(node, "common.body_frame", body_frame, "base_link");
    declare_and_get_parameter<bool>(node, "common.lio_deskewed", lio_deskewed, true);
    declare_and_get_parameter<bool>(node, "common.time_sync_en", time_sync_en, false);
    declare_and_get_parameter<double>(node, "common.time_offset_lidar_to_imu", time_diff_lidar_to_imu, 0.0);

    // node->get_parameter_or<double>("filter_size_corner",filter_size_corner_min,0.5);
    // node->get_parameter_or<double>("filter_size_surf",filter_size_surf_min,0.5);
    // node->get_parameter_or<double>("filter_size_map",filter_size_map_min,0.5);
    // node->get_parameter_or<double>("cube_side_length",cube_len, 200.f);
    // node->get_parameter_or<bool>("feature_extract_enable", p_pre->feature_enabled, false);
    // node->get_parameter_or<bool>("runtime_pos_log_enable", runtime_pos_log, 0);
    // node->get_parameter_or<int>("point_filter_num", p_pre->point_filter_num, 2);
    // node->get_parameter_or<int>("max_iteration", NUM_MAX_ITERATIONS, 4);
    // node->get_parameter_or<string>("map_file_path", map_file_path, "");
    declare_and_get_parameter<double>(node, "filter_size_corner", filter_size_corner_min, 0.5);
    declare_and_get_parameter<double>(node, "filter_size_surf", filter_size_surf_min, 0.5);
    declare_and_get_parameter<double>(node, "filter_size_map", filter_size_map_min, 0.5);
    declare_and_get_parameter<double>(node, "cube_side_length", cube_len, 200.f);
    declare_and_get_parameter<bool>(node, "feature_extract_enable", p_pre->feature_enabled, false);
    declare_and_get_parameter<bool>(node, "runtime_pos_log_enable", runtime_pos_log, 0);
    declare_and_get_parameter<int>(node, "point_filter_num", p_pre->point_filter_num, 2);
    declare_and_get_parameter<int>(node, "max_iteration", NUM_MAX_ITERATIONS, 4);
    declare_and_get_parameter<std::string>(node, "map_file_path", map_file_path, "");



    // node->get_parameter_or<bool>("publish.path_en", path_en, true);
    // node->get_parameter_or<bool>("publish.effect_map_en", effect_pub_en, false);
    // node->get_parameter_or<bool>("publish.map_en", map_pub_en, false);
    // node->get_parameter_or<bool>("publish.scan_publish_en", scan_pub_en, true);
    // node->get_parameter_or<bool>("publish.dense_publish_en", dense_pub_en, true);
    // node->get_parameter_or<bool>("publish.scan_bodyframe_pub_en", scan_body_pub_en, true);
    declare_and_get_parameter<bool>(node, "publish.path_en", path_en, true);
    declare_and_get_parameter<bool>(node, "publish.effect_map_en", effect_pub_en, false);
    declare_and_get_parameter<bool>(node, "publish.map_en", map_pub_en, false);
    declare_and_get_parameter<bool>(node, "publish.scan_publish_en", scan_pub_en, true);
    declare_and_get_parameter<bool>(node, "publish.dense_publish_en", dense_pub_en, true);
    declare_and_get_parameter<bool>(node, "publish.scan_bodyframe_pub_en", scan_body_pub_en, true);


    // node->get_parameter_or<float>("mapping.det_range",DET_RANGE,300.f);
    // node->get_parameter_or<double>("mapping.fov_degree",fov_deg,180.f);
    // node->get_parameter_or<double>("mapping.gyr_cov",gyr_cov,0.1);
    // node->get_parameter_or<double>("mapping.acc_cov",acc_cov,0.1);
    // node->get_parameter_or<double>("mapping.b_gyr_cov",b_gyr_cov,0.0001);
    // node->get_parameter_or<double>("mapping.b_acc_cov",b_acc_cov,0.0001);
    declare_and_get_parameter<float>(node, "mapping.det_range", DET_RANGE, 300.f);
    declare_and_get_parameter<double>(node, "mapping.fov_degree", fov_deg, 180.f);
    declare_and_get_parameter<double>(node, "mapping.gyr_cov", gyr_cov, 0.1);
    declare_and_get_parameter<double>(node, "mapping.acc_cov", acc_cov, 0.1);
    declare_and_get_parameter<double>(node, "mapping.b_gyr_cov", b_gyr_cov, 0.0001);
    declare_and_get_parameter<double>(node, "mapping.b_acc_cov", b_acc_cov, 0.0001);
        
    // 外参确认
    // node->get_parameter_or<bool>("mapping.extrinsic_est_en", extrinsic_est_en, true);
    // node->get_parameter_or<vector<double>>("mapping.extrinsic_T", extrinT, vector<double>());
    // node->get_parameter_or<vector<double>>("mapping.extrinsic_R", extrinR, vector<double>());
    declare_and_get_parameter<bool>(node, "mapping.extrinsic_est_en", extrinsic_est_en, true);
    declare_and_get_parameter<vector<double>>(node, "mapping.extrinsic_T", extrinT, vector<double>());
    declare_and_get_parameter<vector<double>>(node, "mapping.extrinsic_R", extrinR, vector<double>());

    // node->get_parameter_or<double>("preprocess.blind", p_pre->blind, 0.01);
    // node->get_parameter_or<int>("preprocess.lidar_type", p_pre->lidar_type, AVIA);
    // node->get_parameter_or<int>("preprocess.scan_line", p_pre->N_SCANS, 16);
    // node->get_parameter_or<int>("preprocess.timestamp_unit", p_pre->time_unit, US);
    // node->get_parameter_or<int>("preprocess.scan_rate", p_pre->SCAN_RATE, 10);
    declare_and_get_parameter<double>(node, "preprocess.blind", p_pre->blind, 0.01);
    declare_and_get_parameter<int>(node, "preprocess.lidar_type", p_pre->lidar_type, AVIA);
    declare_and_get_parameter<int>(node, "preprocess.scan_line", p_pre->N_SCANS, 16);
    declare_and_get_parameter<int>(node, "preprocess.timestamp_unit", p_pre->time_unit, US);
    declare_and_get_parameter<int>(node, "preprocess.scan_rate", p_pre->SCAN_RATE, 10);

    // node->get_parameter_or<bool>("pcd_save.pcd_save_en", pcd_save_en, false);
    // node->get_parameter_or<int>("pcd_save.interval", pcd_save_interval, -1);
    declare_and_get_parameter<bool>(node, "pcd_save.pcd_save_en", pcd_save_en, false);
    declare_and_get_parameter<int>(node, "pcd_save.interval", pcd_save_interval, -1);
 
}