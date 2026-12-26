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
void car_err_fun(double *nom_x, double *delta_x, double *out_1828779244097081357);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8369708831822828534);
void car_H_mod_fun(double *state, double *out_7075659612903974473);
void car_f_fun(double *state, double dt, double *out_4048382075813964895);
void car_F_fun(double *state, double dt, double *out_1578410709970372059);
void car_h_25(double *state, double *unused, double *out_274727746251140629);
void car_H_25(double *state, double *unused, double *out_6467392635620912303);
void car_h_24(double *state, double *unused, double *out_5893475722669335443);
void car_H_24(double *state, double *unused, double *out_108179170970605798);
void car_h_30(double *state, double *unused, double *out_3067919476122284297);
void car_H_30(double *state, double *unused, double *out_449297705870704452);
void car_h_26(double *state, double *unused, double *out_8979783080173418173);
void car_H_26(double *state, double *unused, double *out_8237848119214583089);
void car_h_27(double *state, double *unused, double *out_1102277579102097448);
void car_H_27(double *state, double *unused, double *out_1725465605929720459);
void car_h_29(double *state, double *unused, double *out_6660987677718574993);
void car_H_29(double *state, double *unused, double *out_3438828332799271492);
void car_h_28(double *state, double *unused, double *out_6980563066660812536);
void car_H_28(double *state, double *unused, double *out_8521227349868802066);
void car_h_31(double *state, double *unused, double *out_3362721782002881721);
void car_H_31(double *state, double *unused, double *out_6436746673743951875);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}