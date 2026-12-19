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
void car_err_fun(double *nom_x, double *delta_x, double *out_1702727625971840604);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5904064114842402187);
void car_H_mod_fun(double *state, double *out_5806710614935203533);
void car_f_fun(double *state, double dt, double *out_6664827655186114807);
void car_F_fun(double *state, double dt, double *out_2820438342602984195);
void car_h_25(double *state, double *unused, double *out_8634343473929636260);
void car_H_25(double *state, double *unused, double *out_2114627418038656272);
void car_h_24(double *state, double *unused, double *out_562289131833613593);
void car_H_24(double *state, double *unused, double *out_58022180966843294);
void car_h_30(double *state, double *unused, double *out_4996893945675613910);
void car_H_30(double *state, double *unused, double *out_2413068912088951926);
void car_h_26(double *state, double *unused, double *out_4209309174505706157);
void car_H_26(double *state, double *unused, double *out_1626875900835399952);
void car_h_27(double *state, double *unused, double *out_3632670206268790615);
void car_H_27(double *state, double *unused, double *out_4587832223889376837);
void car_h_29(double *state, double *unused, double *out_229013270159711037);
void car_H_29(double *state, double *unused, double *out_1902837567774559742);
void car_h_28(double *state, double *unused, double *out_7048943495917860631);
void car_H_28(double *state, double *unused, double *out_60792703790766509);
void car_h_31(double *state, double *unused, double *out_8909537536214142149);
void car_H_31(double *state, double *unused, double *out_2253084003068751428);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}