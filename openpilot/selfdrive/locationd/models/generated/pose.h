#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_5153690809609871683);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5824035282483839647);
void pose_H_mod_fun(double *state, double *out_5713559263870439236);
void pose_f_fun(double *state, double dt, double *out_8630918301939408132);
void pose_F_fun(double *state, double dt, double *out_2793478971910559413);
void pose_h_4(double *state, double *unused, double *out_7989624062015171863);
void pose_H_4(double *state, double *unused, double *out_3893860537964142375);
void pose_h_10(double *state, double *unused, double *out_4661209692430104869);
void pose_H_10(double *state, double *unused, double *out_6313304956120644650);
void pose_h_13(double *state, double *unused, double *out_4409203394174934042);
void pose_H_13(double *state, double *unused, double *out_7106134363296475176);
void pose_h_14(double *state, double *unused, double *out_8227357178803052208);
void pose_H_14(double *state, double *unused, double *out_7857101394303626904);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}