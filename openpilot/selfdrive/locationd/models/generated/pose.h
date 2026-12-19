#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_803573697386198460);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5044102928793629725);
void pose_H_mod_fun(double *state, double *out_6977849423808392218);
void pose_f_fun(double *state, double dt, double *out_6941500742354929172);
void pose_F_fun(double *state, double dt, double *out_5201761076553643544);
void pose_h_4(double *state, double *unused, double *out_818672620213369593);
void pose_H_4(double *state, double *unused, double *out_3777439522706922194);
void pose_h_10(double *state, double *unused, double *out_2474201062171266197);
void pose_H_10(double *state, double *unused, double *out_879362259745994119);
void pose_h_13(double *state, double *unused, double *out_5580950042238543764);
void pose_H_13(double *state, double *unused, double *out_4342041442388766298);
void pose_h_14(double *state, double *unused, double *out_1597604666815629661);
void pose_H_14(double *state, double *unused, double *out_694651090411549898);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}