#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_6520769247912348213) {
   out_6520769247912348213[0] = delta_x[0] + nom_x[0];
   out_6520769247912348213[1] = delta_x[1] + nom_x[1];
   out_6520769247912348213[2] = delta_x[2] + nom_x[2];
   out_6520769247912348213[3] = delta_x[3] + nom_x[3];
   out_6520769247912348213[4] = delta_x[4] + nom_x[4];
   out_6520769247912348213[5] = delta_x[5] + nom_x[5];
   out_6520769247912348213[6] = delta_x[6] + nom_x[6];
   out_6520769247912348213[7] = delta_x[7] + nom_x[7];
   out_6520769247912348213[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2692595395596012816) {
   out_2692595395596012816[0] = -nom_x[0] + true_x[0];
   out_2692595395596012816[1] = -nom_x[1] + true_x[1];
   out_2692595395596012816[2] = -nom_x[2] + true_x[2];
   out_2692595395596012816[3] = -nom_x[3] + true_x[3];
   out_2692595395596012816[4] = -nom_x[4] + true_x[4];
   out_2692595395596012816[5] = -nom_x[5] + true_x[5];
   out_2692595395596012816[6] = -nom_x[6] + true_x[6];
   out_2692595395596012816[7] = -nom_x[7] + true_x[7];
   out_2692595395596012816[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_1272054296815933662) {
   out_1272054296815933662[0] = 1.0;
   out_1272054296815933662[1] = 0.0;
   out_1272054296815933662[2] = 0.0;
   out_1272054296815933662[3] = 0.0;
   out_1272054296815933662[4] = 0.0;
   out_1272054296815933662[5] = 0.0;
   out_1272054296815933662[6] = 0.0;
   out_1272054296815933662[7] = 0.0;
   out_1272054296815933662[8] = 0.0;
   out_1272054296815933662[9] = 0.0;
   out_1272054296815933662[10] = 1.0;
   out_1272054296815933662[11] = 0.0;
   out_1272054296815933662[12] = 0.0;
   out_1272054296815933662[13] = 0.0;
   out_1272054296815933662[14] = 0.0;
   out_1272054296815933662[15] = 0.0;
   out_1272054296815933662[16] = 0.0;
   out_1272054296815933662[17] = 0.0;
   out_1272054296815933662[18] = 0.0;
   out_1272054296815933662[19] = 0.0;
   out_1272054296815933662[20] = 1.0;
   out_1272054296815933662[21] = 0.0;
   out_1272054296815933662[22] = 0.0;
   out_1272054296815933662[23] = 0.0;
   out_1272054296815933662[24] = 0.0;
   out_1272054296815933662[25] = 0.0;
   out_1272054296815933662[26] = 0.0;
   out_1272054296815933662[27] = 0.0;
   out_1272054296815933662[28] = 0.0;
   out_1272054296815933662[29] = 0.0;
   out_1272054296815933662[30] = 1.0;
   out_1272054296815933662[31] = 0.0;
   out_1272054296815933662[32] = 0.0;
   out_1272054296815933662[33] = 0.0;
   out_1272054296815933662[34] = 0.0;
   out_1272054296815933662[35] = 0.0;
   out_1272054296815933662[36] = 0.0;
   out_1272054296815933662[37] = 0.0;
   out_1272054296815933662[38] = 0.0;
   out_1272054296815933662[39] = 0.0;
   out_1272054296815933662[40] = 1.0;
   out_1272054296815933662[41] = 0.0;
   out_1272054296815933662[42] = 0.0;
   out_1272054296815933662[43] = 0.0;
   out_1272054296815933662[44] = 0.0;
   out_1272054296815933662[45] = 0.0;
   out_1272054296815933662[46] = 0.0;
   out_1272054296815933662[47] = 0.0;
   out_1272054296815933662[48] = 0.0;
   out_1272054296815933662[49] = 0.0;
   out_1272054296815933662[50] = 1.0;
   out_1272054296815933662[51] = 0.0;
   out_1272054296815933662[52] = 0.0;
   out_1272054296815933662[53] = 0.0;
   out_1272054296815933662[54] = 0.0;
   out_1272054296815933662[55] = 0.0;
   out_1272054296815933662[56] = 0.0;
   out_1272054296815933662[57] = 0.0;
   out_1272054296815933662[58] = 0.0;
   out_1272054296815933662[59] = 0.0;
   out_1272054296815933662[60] = 1.0;
   out_1272054296815933662[61] = 0.0;
   out_1272054296815933662[62] = 0.0;
   out_1272054296815933662[63] = 0.0;
   out_1272054296815933662[64] = 0.0;
   out_1272054296815933662[65] = 0.0;
   out_1272054296815933662[66] = 0.0;
   out_1272054296815933662[67] = 0.0;
   out_1272054296815933662[68] = 0.0;
   out_1272054296815933662[69] = 0.0;
   out_1272054296815933662[70] = 1.0;
   out_1272054296815933662[71] = 0.0;
   out_1272054296815933662[72] = 0.0;
   out_1272054296815933662[73] = 0.0;
   out_1272054296815933662[74] = 0.0;
   out_1272054296815933662[75] = 0.0;
   out_1272054296815933662[76] = 0.0;
   out_1272054296815933662[77] = 0.0;
   out_1272054296815933662[78] = 0.0;
   out_1272054296815933662[79] = 0.0;
   out_1272054296815933662[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_5393252536476283767) {
   out_5393252536476283767[0] = state[0];
   out_5393252536476283767[1] = state[1];
   out_5393252536476283767[2] = state[2];
   out_5393252536476283767[3] = state[3];
   out_5393252536476283767[4] = state[4];
   out_5393252536476283767[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_5393252536476283767[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_5393252536476283767[7] = state[7];
   out_5393252536476283767[8] = state[8];
}
void F_fun(double *state, double dt, double *out_3083682109472346460) {
   out_3083682109472346460[0] = 1;
   out_3083682109472346460[1] = 0;
   out_3083682109472346460[2] = 0;
   out_3083682109472346460[3] = 0;
   out_3083682109472346460[4] = 0;
   out_3083682109472346460[5] = 0;
   out_3083682109472346460[6] = 0;
   out_3083682109472346460[7] = 0;
   out_3083682109472346460[8] = 0;
   out_3083682109472346460[9] = 0;
   out_3083682109472346460[10] = 1;
   out_3083682109472346460[11] = 0;
   out_3083682109472346460[12] = 0;
   out_3083682109472346460[13] = 0;
   out_3083682109472346460[14] = 0;
   out_3083682109472346460[15] = 0;
   out_3083682109472346460[16] = 0;
   out_3083682109472346460[17] = 0;
   out_3083682109472346460[18] = 0;
   out_3083682109472346460[19] = 0;
   out_3083682109472346460[20] = 1;
   out_3083682109472346460[21] = 0;
   out_3083682109472346460[22] = 0;
   out_3083682109472346460[23] = 0;
   out_3083682109472346460[24] = 0;
   out_3083682109472346460[25] = 0;
   out_3083682109472346460[26] = 0;
   out_3083682109472346460[27] = 0;
   out_3083682109472346460[28] = 0;
   out_3083682109472346460[29] = 0;
   out_3083682109472346460[30] = 1;
   out_3083682109472346460[31] = 0;
   out_3083682109472346460[32] = 0;
   out_3083682109472346460[33] = 0;
   out_3083682109472346460[34] = 0;
   out_3083682109472346460[35] = 0;
   out_3083682109472346460[36] = 0;
   out_3083682109472346460[37] = 0;
   out_3083682109472346460[38] = 0;
   out_3083682109472346460[39] = 0;
   out_3083682109472346460[40] = 1;
   out_3083682109472346460[41] = 0;
   out_3083682109472346460[42] = 0;
   out_3083682109472346460[43] = 0;
   out_3083682109472346460[44] = 0;
   out_3083682109472346460[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_3083682109472346460[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_3083682109472346460[47] = -dt*stiffness_front*state[0]/state[1];
   out_3083682109472346460[48] = -dt*stiffness_front*state[0]/state[1];
   out_3083682109472346460[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_3083682109472346460[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_3083682109472346460[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_3083682109472346460[52] = dt*stiffness_front*state[0]/state[1];
   out_3083682109472346460[53] = -9.8100000000000005*dt;
   out_3083682109472346460[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_3083682109472346460[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_3083682109472346460[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3083682109472346460[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3083682109472346460[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_3083682109472346460[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_3083682109472346460[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_3083682109472346460[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3083682109472346460[62] = 0;
   out_3083682109472346460[63] = 0;
   out_3083682109472346460[64] = 0;
   out_3083682109472346460[65] = 0;
   out_3083682109472346460[66] = 0;
   out_3083682109472346460[67] = 0;
   out_3083682109472346460[68] = 0;
   out_3083682109472346460[69] = 0;
   out_3083682109472346460[70] = 1;
   out_3083682109472346460[71] = 0;
   out_3083682109472346460[72] = 0;
   out_3083682109472346460[73] = 0;
   out_3083682109472346460[74] = 0;
   out_3083682109472346460[75] = 0;
   out_3083682109472346460[76] = 0;
   out_3083682109472346460[77] = 0;
   out_3083682109472346460[78] = 0;
   out_3083682109472346460[79] = 0;
   out_3083682109472346460[80] = 1;
}
void h_25(double *state, double *unused, double *out_5159934730935871175) {
   out_5159934730935871175[0] = state[6];
}
void H_25(double *state, double *unused, double *out_4824854069790440954) {
   out_4824854069790440954[0] = 0;
   out_4824854069790440954[1] = 0;
   out_4824854069790440954[2] = 0;
   out_4824854069790440954[3] = 0;
   out_4824854069790440954[4] = 0;
   out_4824854069790440954[5] = 0;
   out_4824854069790440954[6] = 1;
   out_4824854069790440954[7] = 0;
   out_4824854069790440954[8] = 0;
}
void h_24(double *state, double *unused, double *out_2464164971645648468) {
   out_2464164971645648468[0] = state[4];
   out_2464164971645648468[1] = state[5];
}
void H_24(double *state, double *unused, double *out_1750717736801077147) {
   out_1750717736801077147[0] = 0;
   out_1750717736801077147[1] = 0;
   out_1750717736801077147[2] = 0;
   out_1750717736801077147[3] = 0;
   out_1750717736801077147[4] = 1;
   out_1750717736801077147[5] = 0;
   out_1750717736801077147[6] = 0;
   out_1750717736801077147[7] = 0;
   out_1750717736801077147[8] = 0;
   out_1750717736801077147[9] = 0;
   out_1750717736801077147[10] = 0;
   out_1750717736801077147[11] = 0;
   out_1750717736801077147[12] = 0;
   out_1750717736801077147[13] = 0;
   out_1750717736801077147[14] = 1;
   out_1750717736801077147[15] = 0;
   out_1750717736801077147[16] = 0;
   out_1750717736801077147[17] = 0;
}
void h_30(double *state, double *unused, double *out_1522485202681848825) {
   out_1522485202681848825[0] = state[4];
}
void H_30(double *state, double *unused, double *out_2091836271701175801) {
   out_2091836271701175801[0] = 0;
   out_2091836271701175801[1] = 0;
   out_2091836271701175801[2] = 0;
   out_2091836271701175801[3] = 0;
   out_2091836271701175801[4] = 1;
   out_2091836271701175801[5] = 0;
   out_2091836271701175801[6] = 0;
   out_2091836271701175801[7] = 0;
   out_2091836271701175801[8] = 0;
}
void h_26(double *state, double *unused, double *out_6524158470342694470) {
   out_6524158470342694470[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8566357388664497178) {
   out_8566357388664497178[0] = 0;
   out_8566357388664497178[1] = 0;
   out_8566357388664497178[2] = 0;
   out_8566357388664497178[3] = 0;
   out_8566357388664497178[4] = 0;
   out_8566357388664497178[5] = 0;
   out_8566357388664497178[6] = 0;
   out_8566357388664497178[7] = 1;
   out_8566357388664497178[8] = 0;
}
void h_27(double *state, double *unused, double *out_3557902188932821151) {
   out_3557902188932821151[0] = state[3];
}
void H_27(double *state, double *unused, double *out_82927040099249110) {
   out_82927040099249110[0] = 0;
   out_82927040099249110[1] = 0;
   out_82927040099249110[2] = 0;
   out_82927040099249110[3] = 1;
   out_82927040099249110[4] = 0;
   out_82927040099249110[5] = 0;
   out_82927040099249110[6] = 0;
   out_82927040099249110[7] = 0;
   out_82927040099249110[8] = 0;
}
void h_29(double *state, double *unused, double *out_7921526720095697971) {
   out_7921526720095697971[0] = state[1];
}
void H_29(double *state, double *unused, double *out_2602067616015567985) {
   out_2602067616015567985[0] = 0;
   out_2602067616015567985[1] = 1;
   out_2602067616015567985[2] = 0;
   out_2602067616015567985[3] = 0;
   out_2602067616015567985[4] = 0;
   out_2602067616015567985[5] = 0;
   out_2602067616015567985[6] = 0;
   out_2602067616015567985[7] = 0;
   out_2602067616015567985[8] = 0;
}
void h_28(double *state, double *unused, double *out_9140230635281866295) {
   out_9140230635281866295[0] = state[0];
}
void H_28(double *state, double *unused, double *out_2480331401053962589) {
   out_2480331401053962589[0] = 1;
   out_2480331401053962589[1] = 0;
   out_2480331401053962589[2] = 0;
   out_2480331401053962589[3] = 0;
   out_2480331401053962589[4] = 0;
   out_2480331401053962589[5] = 0;
   out_2480331401053962589[6] = 0;
   out_2480331401053962589[7] = 0;
   out_2480331401053962589[8] = 0;
}
void h_31(double *state, double *unused, double *out_5305454555156526146) {
   out_5305454555156526146[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4794208107913480526) {
   out_4794208107913480526[0] = 0;
   out_4794208107913480526[1] = 0;
   out_4794208107913480526[2] = 0;
   out_4794208107913480526[3] = 0;
   out_4794208107913480526[4] = 0;
   out_4794208107913480526[5] = 0;
   out_4794208107913480526[6] = 0;
   out_4794208107913480526[7] = 0;
   out_4794208107913480526[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_6520769247912348213) {
  err_fun(nom_x, delta_x, out_6520769247912348213);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2692595395596012816) {
  inv_err_fun(nom_x, true_x, out_2692595395596012816);
}
void car_H_mod_fun(double *state, double *out_1272054296815933662) {
  H_mod_fun(state, out_1272054296815933662);
}
void car_f_fun(double *state, double dt, double *out_5393252536476283767) {
  f_fun(state,  dt, out_5393252536476283767);
}
void car_F_fun(double *state, double dt, double *out_3083682109472346460) {
  F_fun(state,  dt, out_3083682109472346460);
}
void car_h_25(double *state, double *unused, double *out_5159934730935871175) {
  h_25(state, unused, out_5159934730935871175);
}
void car_H_25(double *state, double *unused, double *out_4824854069790440954) {
  H_25(state, unused, out_4824854069790440954);
}
void car_h_24(double *state, double *unused, double *out_2464164971645648468) {
  h_24(state, unused, out_2464164971645648468);
}
void car_H_24(double *state, double *unused, double *out_1750717736801077147) {
  H_24(state, unused, out_1750717736801077147);
}
void car_h_30(double *state, double *unused, double *out_1522485202681848825) {
  h_30(state, unused, out_1522485202681848825);
}
void car_H_30(double *state, double *unused, double *out_2091836271701175801) {
  H_30(state, unused, out_2091836271701175801);
}
void car_h_26(double *state, double *unused, double *out_6524158470342694470) {
  h_26(state, unused, out_6524158470342694470);
}
void car_H_26(double *state, double *unused, double *out_8566357388664497178) {
  H_26(state, unused, out_8566357388664497178);
}
void car_h_27(double *state, double *unused, double *out_3557902188932821151) {
  h_27(state, unused, out_3557902188932821151);
}
void car_H_27(double *state, double *unused, double *out_82927040099249110) {
  H_27(state, unused, out_82927040099249110);
}
void car_h_29(double *state, double *unused, double *out_7921526720095697971) {
  h_29(state, unused, out_7921526720095697971);
}
void car_H_29(double *state, double *unused, double *out_2602067616015567985) {
  H_29(state, unused, out_2602067616015567985);
}
void car_h_28(double *state, double *unused, double *out_9140230635281866295) {
  h_28(state, unused, out_9140230635281866295);
}
void car_H_28(double *state, double *unused, double *out_2480331401053962589) {
  H_28(state, unused, out_2480331401053962589);
}
void car_h_31(double *state, double *unused, double *out_5305454555156526146) {
  h_31(state, unused, out_5305454555156526146);
}
void car_H_31(double *state, double *unused, double *out_4794208107913480526) {
  H_31(state, unused, out_4794208107913480526);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
