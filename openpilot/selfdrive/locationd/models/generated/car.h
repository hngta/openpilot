#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_2371237597708807049);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3578436975907153712);
void car_H_mod_fun(double *state, double *out_5858668852549432818);
void car_f_fun(double *state, double dt, double *out_6961825827899324871);
void car_F_fun(double *state, double dt, double *out_6323479028335029611);
void car_h_25(double *state, double *unused, double *out_3957575964878650061);
void car_H_25(double *state, double *unused, double *out_4666737188186258993);
void car_h_24(double *state, double *unused, double *out_552172887852339066);
void car_H_24(double *state, double *unused, double *out_1108811589383935857);
void car_h_30(double *state, double *unused, double *out_7718332882480550619);
void car_H_30(double *state, double *unused, double *out_9194433518313867191);
void car_h_26(double *state, double *unused, double *out_1077976581785446521);
void car_H_26(double *state, double *unused, double *out_8408240507060315217);
void car_h_27(double *state, double *unused, double *out_2834667008753081718);
void car_H_27(double *state, double *unused, double *out_7077547243595259514);
void car_h_29(double *state, double *unused, double *out_6303050275930769464);
void car_H_29(double *state, double *unused, double *out_8684202173999475007);
void car_h_28(double *state, double *unused, double *out_7836340276413927363);
void car_H_28(double *state, double *unused, double *out_6720571902434148756);
void car_h_31(double *state, double *unused, double *out_5596258997912908514);
void car_H_31(double *state, double *unused, double *out_9034448609293666693);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}