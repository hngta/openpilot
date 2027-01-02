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
void car_err_fun(double *nom_x, double *delta_x, double *out_7720273051876259152);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4569630530615344471);
void car_H_mod_fun(double *state, double *out_5391151422819027705);
void car_f_fun(double *state, double dt, double *out_178091223890653452);
void car_F_fun(double *state, double dt, double *out_332553719462057052);
void car_h_25(double *state, double *unused, double *out_5790065683370126894);
void car_H_25(double *state, double *unused, double *out_4885816980618730993);
void car_h_24(double *state, double *unused, double *out_6370001174007670837);
void car_H_24(double *state, double *unused, double *out_884104901988222360);
void car_h_30(double *state, double *unused, double *out_1973199573450545547);
void car_H_30(double *state, double *unused, double *out_2030873360872885762);
void car_h_26(double *state, double *unused, double *out_5378721624261853054);
void car_H_26(double *state, double *unused, double *out_8627320299492787217);
void car_h_27(double *state, double *unused, double *out_608975834043722252);
void car_H_27(double *state, double *unused, double *out_143889950927539149);
void car_h_29(double *state, double *unused, double *out_3028473694210300098);
void car_H_29(double *state, double *unused, double *out_2541104705187277946);
void car_h_28(double *state, double *unused, double *out_373108259291575860);
void car_H_28(double *state, double *unused, double *out_2541294311882252628);
void car_h_31(double *state, double *unused, double *out_5885843163989073786);
void car_H_31(double *state, double *unused, double *out_4855171018741770565);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}