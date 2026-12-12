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
void car_err_fun(double *nom_x, double *delta_x, double *out_5085699112454625186);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8409455936231010041);
void car_H_mod_fun(double *state, double *out_5702121187459179185);
void car_f_fun(double *state, double dt, double *out_1153343745371341109);
void car_F_fun(double *state, double dt, double *out_1060401342014320161);
void car_h_25(double *state, double *unused, double *out_7584046327953163053);
void car_H_25(double *state, double *unused, double *out_5196786745258882473);
void car_h_24(double *state, double *unused, double *out_7399618741376987407);
void car_H_24(double *state, double *unused, double *out_1378785061332635628);
void car_h_30(double *state, double *unused, double *out_7859240390237668942);
void car_H_30(double *state, double *unused, double *out_1719903596232734282);
void car_h_26(double *state, double *unused, double *out_7983098362663185023);
void car_H_26(double *state, double *unused, double *out_4539932681148570569);
void car_h_27(double *state, double *unused, double *out_5861024478095542918);
void car_H_27(double *state, double *unused, double *out_454859715567690629);
void car_h_29(double *state, double *unused, double *out_5585830415811037029);
void car_H_29(double *state, double *unused, double *out_2230134940547126466);
void car_h_28(double *state, double *unused, double *out_931218495536188861);
void car_H_28(double *state, double *unused, double *out_2852264076522404108);
void car_h_31(double *state, double *unused, double *out_6764394447477016699);
void car_H_31(double *state, double *unused, double *out_5166140783381922045);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}