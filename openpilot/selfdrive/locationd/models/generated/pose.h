#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7866803134480142630);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5590599877404586915);
void pose_H_mod_fun(double *state, double *out_8541636927052789297);
void pose_f_fun(double *state, double dt, double *out_3869089453741761531);
void pose_F_fun(double *state, double dt, double *out_5310436909960290026);
void pose_h_4(double *state, double *unused, double *out_299660366317147036);
void pose_H_4(double *state, double *unused, double *out_6133299936812854747);
void pose_h_10(double *state, double *unused, double *out_4733964662249047013);
void pose_H_10(double *state, double *unused, double *out_3810549590801266853);
void pose_h_13(double *state, double *unused, double *out_3850817278179445038);
void pose_H_13(double *state, double *unused, double *out_2921026111480521946);
void pose_h_14(double *state, double *unused, double *out_3692510807565806247);
void pose_H_14(double *state, double *unused, double *out_2170059080473370218);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}