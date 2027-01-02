#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_6060222494026744271);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5478241122510880224);
void pose_H_mod_fun(double *state, double *out_6815133486425880698);
void pose_f_fun(double *state, double dt, double *out_9021574645940571755);
void pose_F_fun(double *state, double dt, double *out_3099173047685172784);
void pose_h_4(double *state, double *unused, double *out_1119412315917980472);
void pose_H_4(double *state, double *unused, double *out_5617186004542982594);
void pose_h_10(double *state, double *unused, double *out_855861911657187375);
void pose_H_10(double *state, double *unused, double *out_3251280408350865517);
void pose_h_13(double *state, double *unused, double *out_967239126347344588);
void pose_H_13(double *state, double *unused, double *out_2404912179210649793);
void pose_h_14(double *state, double *unused, double *out_3919564133708897047);
void pose_H_14(double *state, double *unused, double *out_8699974436838354890);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}