#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1996718183967540431);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6843553647071726862);
void pose_H_mod_fun(double *state, double *out_8883627208181487982);
void pose_f_fun(double *state, double dt, double *out_8645189525676232011);
void pose_F_fun(double *state, double dt, double *out_4943305046667919471);
void pose_h_4(double *state, double *unused, double *out_3415036993362941279);
void pose_H_4(double *state, double *unused, double *out_3035545401429529261);
void pose_h_10(double *state, double *unused, double *out_7545270040049755478);
void pose_H_10(double *state, double *unused, double *out_9029873541249175537);
void pose_h_13(double *state, double *unused, double *out_3515450043240781297);
void pose_H_13(double *state, double *unused, double *out_6247819226761862062);
void pose_h_14(double *state, double *unused, double *out_4636929634776046219);
void pose_H_14(double *state, double *unused, double *out_6998786257769013790);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}