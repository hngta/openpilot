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
void car_err_fun(double *nom_x, double *delta_x, double *out_2692171954789377782);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1914733276534961923);
void car_H_mod_fun(double *state, double *out_6671367943448713620);
void car_f_fun(double *state, double dt, double *out_1226257320879959611);
void car_F_fun(double *state, double dt, double *out_6425880021160056950);
void car_h_25(double *state, double *unused, double *out_8403245820486378766);
void car_H_25(double *state, double *unused, double *out_1767676118264048780);
void car_h_24(double *state, double *unused, double *out_2732143944240866973);
void car_H_24(double *state, double *unused, double *out_2238133600307387504);
void car_h_30(double *state, double *unused, double *out_2162225602469123665);
void car_H_30(double *state, double *unused, double *out_1897015065407288850);
void car_h_26(double *state, double *unused, double *out_1075498954112659338);
void car_H_26(double *state, double *unused, double *out_5509179437138105004);
void car_h_27(double *state, double *unused, double *out_9006561705162856283);
void car_H_27(double *state, double *unused, double *out_4071778377207713761);
void car_h_29(double *state, double *unused, double *out_5802732840292672983);
void car_H_29(double *state, double *unused, double *out_5785141104077264794);
void car_h_28(double *state, double *unused, double *out_24592533156015518);
void car_H_28(double *state, double *unused, double *out_3821510832511938543);
void car_h_31(double *state, double *unused, double *out_5455519830130893805);
void car_H_31(double *state, double *unused, double *out_1737030156387088352);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}