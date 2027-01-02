#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2936770190130468550);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7901153740282647832);
void pose_H_mod_fun(double *state, double *out_3935969751662371881);
void pose_f_fun(double *state, double dt, double *out_4092639101022960190);
void pose_F_fun(double *state, double dt, double *out_4655864177962815115);
void pose_h_4(double *state, double *unused, double *out_8101120830148080766);
void pose_H_4(double *state, double *unused, double *out_164162541818464309);
void pose_h_10(double *state, double *unused, double *out_1903715808138727206);
void pose_H_10(double *state, double *unused, double *out_6741867210999663133);
void pose_h_13(double *state, double *unused, double *out_2890386872597815864);
void pose_H_13(double *state, double *unused, double *out_7446468666498236620);
void pose_h_14(double *state, double *unused, double *out_1526986779331240969);
void pose_H_14(double *state, double *unused, double *out_3799078314521020220);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}