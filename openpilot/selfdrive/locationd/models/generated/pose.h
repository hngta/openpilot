#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_9164584407942509216);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7337181499264463942);
void pose_H_mod_fun(double *state, double *out_3224594848989829956);
void pose_f_fun(double *state, double dt, double *out_8557916847491380894);
void pose_F_fun(double *state, double dt, double *out_8642760846044671690);
void pose_h_4(double *state, double *unused, double *out_5250368503544986640);
void pose_H_4(double *state, double *unused, double *out_2623486957762128765);
void pose_h_10(double *state, double *unused, double *out_8071284228444890765);
void pose_H_10(double *state, double *unused, double *out_4722609572487961834);
void pose_h_13(double *state, double *unused, double *out_4385668802891689757);
void pose_H_13(double *state, double *unused, double *out_588786867570204036);
void pose_h_14(double *state, double *unused, double *out_7422190683826941327);
void pose_H_14(double *state, double *unused, double *out_1339753898577355764);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}