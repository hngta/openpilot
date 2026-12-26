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
void car_err_fun(double *nom_x, double *delta_x, double *out_6520769247912348213);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2692595395596012816);
void car_H_mod_fun(double *state, double *out_1272054296815933662);
void car_f_fun(double *state, double dt, double *out_5393252536476283767);
void car_F_fun(double *state, double dt, double *out_3083682109472346460);
void car_h_25(double *state, double *unused, double *out_5159934730935871175);
void car_H_25(double *state, double *unused, double *out_4824854069790440954);
void car_h_24(double *state, double *unused, double *out_2464164971645648468);
void car_H_24(double *state, double *unused, double *out_1750717736801077147);
void car_h_30(double *state, double *unused, double *out_1522485202681848825);
void car_H_30(double *state, double *unused, double *out_2091836271701175801);
void car_h_26(double *state, double *unused, double *out_6524158470342694470);
void car_H_26(double *state, double *unused, double *out_8566357388664497178);
void car_h_27(double *state, double *unused, double *out_3557902188932821151);
void car_H_27(double *state, double *unused, double *out_82927040099249110);
void car_h_29(double *state, double *unused, double *out_7921526720095697971);
void car_H_29(double *state, double *unused, double *out_2602067616015567985);
void car_h_28(double *state, double *unused, double *out_9140230635281866295);
void car_H_28(double *state, double *unused, double *out_2480331401053962589);
void car_h_31(double *state, double *unused, double *out_5305454555156526146);
void car_H_31(double *state, double *unused, double *out_4794208107913480526);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}