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
void car_err_fun(double *nom_x, double *delta_x, double *out_6213865023345656799);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1915009827514856938);
void car_H_mod_fun(double *state, double *out_3516844284278172046);
void car_f_fun(double *state, double dt, double *out_345934813019101826);
void car_F_fun(double *state, double dt, double *out_8412972494573904198);
void car_h_25(double *state, double *unused, double *out_7586149360471007516);
void car_H_25(double *state, double *unused, double *out_4404493748695687759);
void car_h_24(double *state, double *unused, double *out_2644644579158078745);
void car_H_24(double *state, double *unused, double *out_990202236552633299);
void car_h_30(double *state, double *unused, double *out_910511320792732476);
void car_H_30(double *state, double *unused, double *out_123202581431920439);
void car_h_26(double *state, double *unused, double *out_3003601776821646838);
void car_H_26(double *state, double *unused, double *out_662990429821631535);
void car_h_27(double *state, double *unused, double *out_5858921445577698455);
void car_H_27(double *state, double *unused, double *out_2297965893232345350);
void car_h_29(double *state, double *unused, double *out_7309552838206581622);
void car_H_29(double *state, double *unused, double *out_387028762882471745);
void car_h_28(double *state, double *unused, double *out_5152679193703152348);
void car_H_28(double *state, double *unused, double *out_2350659034447797996);
void car_h_31(double *state, double *unused, double *out_7310955298186501627);
void car_H_31(double *state, double *unused, double *out_36782327588280059);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}