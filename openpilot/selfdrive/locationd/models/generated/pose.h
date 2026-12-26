#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_4310275395249265470);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_942809950427347198);
void pose_H_mod_fun(double *state, double *out_7194336745206369219);
void pose_f_fun(double *state, double dt, double *out_1082852828475848337);
void pose_F_fun(double *state, double dt, double *out_3980076851448167705);
void pose_h_4(double *state, double *unused, double *out_7751840559996850995);
void pose_H_4(double *state, double *unused, double *out_7480600118659274825);
void pose_h_10(double *state, double *unused, double *out_4137984271379960891);
void pose_H_10(double *state, double *unused, double *out_5183846207115229225);
void pose_h_13(double *state, double *unused, double *out_6332656809843529430);
void pose_H_13(double *state, double *unused, double *out_130031089657426104);
void pose_h_14(double *state, double *unused, double *out_5643462094122302826);
void pose_H_14(double *state, double *unused, double *out_7883355522754904495);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}