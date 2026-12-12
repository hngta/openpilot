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
void err_fun(double *nom_x, double *delta_x, double *out_5085699112454625186) {
   out_5085699112454625186[0] = delta_x[0] + nom_x[0];
   out_5085699112454625186[1] = delta_x[1] + nom_x[1];
   out_5085699112454625186[2] = delta_x[2] + nom_x[2];
   out_5085699112454625186[3] = delta_x[3] + nom_x[3];
   out_5085699112454625186[4] = delta_x[4] + nom_x[4];
   out_5085699112454625186[5] = delta_x[5] + nom_x[5];
   out_5085699112454625186[6] = delta_x[6] + nom_x[6];
   out_5085699112454625186[7] = delta_x[7] + nom_x[7];
   out_5085699112454625186[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8409455936231010041) {
   out_8409455936231010041[0] = -nom_x[0] + true_x[0];
   out_8409455936231010041[1] = -nom_x[1] + true_x[1];
   out_8409455936231010041[2] = -nom_x[2] + true_x[2];
   out_8409455936231010041[3] = -nom_x[3] + true_x[3];
   out_8409455936231010041[4] = -nom_x[4] + true_x[4];
   out_8409455936231010041[5] = -nom_x[5] + true_x[5];
   out_8409455936231010041[6] = -nom_x[6] + true_x[6];
   out_8409455936231010041[7] = -nom_x[7] + true_x[7];
   out_8409455936231010041[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_5702121187459179185) {
   out_5702121187459179185[0] = 1.0;
   out_5702121187459179185[1] = 0.0;
   out_5702121187459179185[2] = 0.0;
   out_5702121187459179185[3] = 0.0;
   out_5702121187459179185[4] = 0.0;
   out_5702121187459179185[5] = 0.0;
   out_5702121187459179185[6] = 0.0;
   out_5702121187459179185[7] = 0.0;
   out_5702121187459179185[8] = 0.0;
   out_5702121187459179185[9] = 0.0;
   out_5702121187459179185[10] = 1.0;
   out_5702121187459179185[11] = 0.0;
   out_5702121187459179185[12] = 0.0;
   out_5702121187459179185[13] = 0.0;
   out_5702121187459179185[14] = 0.0;
   out_5702121187459179185[15] = 0.0;
   out_5702121187459179185[16] = 0.0;
   out_5702121187459179185[17] = 0.0;
   out_5702121187459179185[18] = 0.0;
   out_5702121187459179185[19] = 0.0;
   out_5702121187459179185[20] = 1.0;
   out_5702121187459179185[21] = 0.0;
   out_5702121187459179185[22] = 0.0;
   out_5702121187459179185[23] = 0.0;
   out_5702121187459179185[24] = 0.0;
   out_5702121187459179185[25] = 0.0;
   out_5702121187459179185[26] = 0.0;
   out_5702121187459179185[27] = 0.0;
   out_5702121187459179185[28] = 0.0;
   out_5702121187459179185[29] = 0.0;
   out_5702121187459179185[30] = 1.0;
   out_5702121187459179185[31] = 0.0;
   out_5702121187459179185[32] = 0.0;
   out_5702121187459179185[33] = 0.0;
   out_5702121187459179185[34] = 0.0;
   out_5702121187459179185[35] = 0.0;
   out_5702121187459179185[36] = 0.0;
   out_5702121187459179185[37] = 0.0;
   out_5702121187459179185[38] = 0.0;
   out_5702121187459179185[39] = 0.0;
   out_5702121187459179185[40] = 1.0;
   out_5702121187459179185[41] = 0.0;
   out_5702121187459179185[42] = 0.0;
   out_5702121187459179185[43] = 0.0;
   out_5702121187459179185[44] = 0.0;
   out_5702121187459179185[45] = 0.0;
   out_5702121187459179185[46] = 0.0;
   out_5702121187459179185[47] = 0.0;
   out_5702121187459179185[48] = 0.0;
   out_5702121187459179185[49] = 0.0;
   out_5702121187459179185[50] = 1.0;
   out_5702121187459179185[51] = 0.0;
   out_5702121187459179185[52] = 0.0;
   out_5702121187459179185[53] = 0.0;
   out_5702121187459179185[54] = 0.0;
   out_5702121187459179185[55] = 0.0;
   out_5702121187459179185[56] = 0.0;
   out_5702121187459179185[57] = 0.0;
   out_5702121187459179185[58] = 0.0;
   out_5702121187459179185[59] = 0.0;
   out_5702121187459179185[60] = 1.0;
   out_5702121187459179185[61] = 0.0;
   out_5702121187459179185[62] = 0.0;
   out_5702121187459179185[63] = 0.0;
   out_5702121187459179185[64] = 0.0;
   out_5702121187459179185[65] = 0.0;
   out_5702121187459179185[66] = 0.0;
   out_5702121187459179185[67] = 0.0;
   out_5702121187459179185[68] = 0.0;
   out_5702121187459179185[69] = 0.0;
   out_5702121187459179185[70] = 1.0;
   out_5702121187459179185[71] = 0.0;
   out_5702121187459179185[72] = 0.0;
   out_5702121187459179185[73] = 0.0;
   out_5702121187459179185[74] = 0.0;
   out_5702121187459179185[75] = 0.0;
   out_5702121187459179185[76] = 0.0;
   out_5702121187459179185[77] = 0.0;
   out_5702121187459179185[78] = 0.0;
   out_5702121187459179185[79] = 0.0;
   out_5702121187459179185[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_1153343745371341109) {
   out_1153343745371341109[0] = state[0];
   out_1153343745371341109[1] = state[1];
   out_1153343745371341109[2] = state[2];
   out_1153343745371341109[3] = state[3];
   out_1153343745371341109[4] = state[4];
   out_1153343745371341109[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_1153343745371341109[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_1153343745371341109[7] = state[7];
   out_1153343745371341109[8] = state[8];
}
void F_fun(double *state, double dt, double *out_1060401342014320161) {
   out_1060401342014320161[0] = 1;
   out_1060401342014320161[1] = 0;
   out_1060401342014320161[2] = 0;
   out_1060401342014320161[3] = 0;
   out_1060401342014320161[4] = 0;
   out_1060401342014320161[5] = 0;
   out_1060401342014320161[6] = 0;
   out_1060401342014320161[7] = 0;
   out_1060401342014320161[8] = 0;
   out_1060401342014320161[9] = 0;
   out_1060401342014320161[10] = 1;
   out_1060401342014320161[11] = 0;
   out_1060401342014320161[12] = 0;
   out_1060401342014320161[13] = 0;
   out_1060401342014320161[14] = 0;
   out_1060401342014320161[15] = 0;
   out_1060401342014320161[16] = 0;
   out_1060401342014320161[17] = 0;
   out_1060401342014320161[18] = 0;
   out_1060401342014320161[19] = 0;
   out_1060401342014320161[20] = 1;
   out_1060401342014320161[21] = 0;
   out_1060401342014320161[22] = 0;
   out_1060401342014320161[23] = 0;
   out_1060401342014320161[24] = 0;
   out_1060401342014320161[25] = 0;
   out_1060401342014320161[26] = 0;
   out_1060401342014320161[27] = 0;
   out_1060401342014320161[28] = 0;
   out_1060401342014320161[29] = 0;
   out_1060401342014320161[30] = 1;
   out_1060401342014320161[31] = 0;
   out_1060401342014320161[32] = 0;
   out_1060401342014320161[33] = 0;
   out_1060401342014320161[34] = 0;
   out_1060401342014320161[35] = 0;
   out_1060401342014320161[36] = 0;
   out_1060401342014320161[37] = 0;
   out_1060401342014320161[38] = 0;
   out_1060401342014320161[39] = 0;
   out_1060401342014320161[40] = 1;
   out_1060401342014320161[41] = 0;
   out_1060401342014320161[42] = 0;
   out_1060401342014320161[43] = 0;
   out_1060401342014320161[44] = 0;
   out_1060401342014320161[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_1060401342014320161[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_1060401342014320161[47] = -dt*stiffness_front*state[0]/state[1];
   out_1060401342014320161[48] = -dt*stiffness_front*state[0]/state[1];
   out_1060401342014320161[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_1060401342014320161[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_1060401342014320161[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_1060401342014320161[52] = dt*stiffness_front*state[0]/state[1];
   out_1060401342014320161[53] = -9.8100000000000005*dt;
   out_1060401342014320161[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_1060401342014320161[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_1060401342014320161[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1060401342014320161[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1060401342014320161[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_1060401342014320161[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_1060401342014320161[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_1060401342014320161[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1060401342014320161[62] = 0;
   out_1060401342014320161[63] = 0;
   out_1060401342014320161[64] = 0;
   out_1060401342014320161[65] = 0;
   out_1060401342014320161[66] = 0;
   out_1060401342014320161[67] = 0;
   out_1060401342014320161[68] = 0;
   out_1060401342014320161[69] = 0;
   out_1060401342014320161[70] = 1;
   out_1060401342014320161[71] = 0;
   out_1060401342014320161[72] = 0;
   out_1060401342014320161[73] = 0;
   out_1060401342014320161[74] = 0;
   out_1060401342014320161[75] = 0;
   out_1060401342014320161[76] = 0;
   out_1060401342014320161[77] = 0;
   out_1060401342014320161[78] = 0;
   out_1060401342014320161[79] = 0;
   out_1060401342014320161[80] = 1;
}
void h_25(double *state, double *unused, double *out_7584046327953163053) {
   out_7584046327953163053[0] = state[6];
}
void H_25(double *state, double *unused, double *out_5196786745258882473) {
   out_5196786745258882473[0] = 0;
   out_5196786745258882473[1] = 0;
   out_5196786745258882473[2] = 0;
   out_5196786745258882473[3] = 0;
   out_5196786745258882473[4] = 0;
   out_5196786745258882473[5] = 0;
   out_5196786745258882473[6] = 1;
   out_5196786745258882473[7] = 0;
   out_5196786745258882473[8] = 0;
}
void h_24(double *state, double *unused, double *out_7399618741376987407) {
   out_7399618741376987407[0] = state[4];
   out_7399618741376987407[1] = state[5];
}
void H_24(double *state, double *unused, double *out_1378785061332635628) {
   out_1378785061332635628[0] = 0;
   out_1378785061332635628[1] = 0;
   out_1378785061332635628[2] = 0;
   out_1378785061332635628[3] = 0;
   out_1378785061332635628[4] = 1;
   out_1378785061332635628[5] = 0;
   out_1378785061332635628[6] = 0;
   out_1378785061332635628[7] = 0;
   out_1378785061332635628[8] = 0;
   out_1378785061332635628[9] = 0;
   out_1378785061332635628[10] = 0;
   out_1378785061332635628[11] = 0;
   out_1378785061332635628[12] = 0;
   out_1378785061332635628[13] = 0;
   out_1378785061332635628[14] = 1;
   out_1378785061332635628[15] = 0;
   out_1378785061332635628[16] = 0;
   out_1378785061332635628[17] = 0;
}
void h_30(double *state, double *unused, double *out_7859240390237668942) {
   out_7859240390237668942[0] = state[4];
}
void H_30(double *state, double *unused, double *out_1719903596232734282) {
   out_1719903596232734282[0] = 0;
   out_1719903596232734282[1] = 0;
   out_1719903596232734282[2] = 0;
   out_1719903596232734282[3] = 0;
   out_1719903596232734282[4] = 1;
   out_1719903596232734282[5] = 0;
   out_1719903596232734282[6] = 0;
   out_1719903596232734282[7] = 0;
   out_1719903596232734282[8] = 0;
}
void h_26(double *state, double *unused, double *out_7983098362663185023) {
   out_7983098362663185023[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4539932681148570569) {
   out_4539932681148570569[0] = 0;
   out_4539932681148570569[1] = 0;
   out_4539932681148570569[2] = 0;
   out_4539932681148570569[3] = 0;
   out_4539932681148570569[4] = 0;
   out_4539932681148570569[5] = 0;
   out_4539932681148570569[6] = 0;
   out_4539932681148570569[7] = 1;
   out_4539932681148570569[8] = 0;
}
void h_27(double *state, double *unused, double *out_5861024478095542918) {
   out_5861024478095542918[0] = state[3];
}
void H_27(double *state, double *unused, double *out_454859715567690629) {
   out_454859715567690629[0] = 0;
   out_454859715567690629[1] = 0;
   out_454859715567690629[2] = 0;
   out_454859715567690629[3] = 1;
   out_454859715567690629[4] = 0;
   out_454859715567690629[5] = 0;
   out_454859715567690629[6] = 0;
   out_454859715567690629[7] = 0;
   out_454859715567690629[8] = 0;
}
void h_29(double *state, double *unused, double *out_5585830415811037029) {
   out_5585830415811037029[0] = state[1];
}
void H_29(double *state, double *unused, double *out_2230134940547126466) {
   out_2230134940547126466[0] = 0;
   out_2230134940547126466[1] = 1;
   out_2230134940547126466[2] = 0;
   out_2230134940547126466[3] = 0;
   out_2230134940547126466[4] = 0;
   out_2230134940547126466[5] = 0;
   out_2230134940547126466[6] = 0;
   out_2230134940547126466[7] = 0;
   out_2230134940547126466[8] = 0;
}
void h_28(double *state, double *unused, double *out_931218495536188861) {
   out_931218495536188861[0] = state[0];
}
void H_28(double *state, double *unused, double *out_2852264076522404108) {
   out_2852264076522404108[0] = 1;
   out_2852264076522404108[1] = 0;
   out_2852264076522404108[2] = 0;
   out_2852264076522404108[3] = 0;
   out_2852264076522404108[4] = 0;
   out_2852264076522404108[5] = 0;
   out_2852264076522404108[6] = 0;
   out_2852264076522404108[7] = 0;
   out_2852264076522404108[8] = 0;
}
void h_31(double *state, double *unused, double *out_6764394447477016699) {
   out_6764394447477016699[0] = state[8];
}
void H_31(double *state, double *unused, double *out_5166140783381922045) {
   out_5166140783381922045[0] = 0;
   out_5166140783381922045[1] = 0;
   out_5166140783381922045[2] = 0;
   out_5166140783381922045[3] = 0;
   out_5166140783381922045[4] = 0;
   out_5166140783381922045[5] = 0;
   out_5166140783381922045[6] = 0;
   out_5166140783381922045[7] = 0;
   out_5166140783381922045[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_5085699112454625186) {
  err_fun(nom_x, delta_x, out_5085699112454625186);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8409455936231010041) {
  inv_err_fun(nom_x, true_x, out_8409455936231010041);
}
void car_H_mod_fun(double *state, double *out_5702121187459179185) {
  H_mod_fun(state, out_5702121187459179185);
}
void car_f_fun(double *state, double dt, double *out_1153343745371341109) {
  f_fun(state,  dt, out_1153343745371341109);
}
void car_F_fun(double *state, double dt, double *out_1060401342014320161) {
  F_fun(state,  dt, out_1060401342014320161);
}
void car_h_25(double *state, double *unused, double *out_7584046327953163053) {
  h_25(state, unused, out_7584046327953163053);
}
void car_H_25(double *state, double *unused, double *out_5196786745258882473) {
  H_25(state, unused, out_5196786745258882473);
}
void car_h_24(double *state, double *unused, double *out_7399618741376987407) {
  h_24(state, unused, out_7399618741376987407);
}
void car_H_24(double *state, double *unused, double *out_1378785061332635628) {
  H_24(state, unused, out_1378785061332635628);
}
void car_h_30(double *state, double *unused, double *out_7859240390237668942) {
  h_30(state, unused, out_7859240390237668942);
}
void car_H_30(double *state, double *unused, double *out_1719903596232734282) {
  H_30(state, unused, out_1719903596232734282);
}
void car_h_26(double *state, double *unused, double *out_7983098362663185023) {
  h_26(state, unused, out_7983098362663185023);
}
void car_H_26(double *state, double *unused, double *out_4539932681148570569) {
  H_26(state, unused, out_4539932681148570569);
}
void car_h_27(double *state, double *unused, double *out_5861024478095542918) {
  h_27(state, unused, out_5861024478095542918);
}
void car_H_27(double *state, double *unused, double *out_454859715567690629) {
  H_27(state, unused, out_454859715567690629);
}
void car_h_29(double *state, double *unused, double *out_5585830415811037029) {
  h_29(state, unused, out_5585830415811037029);
}
void car_H_29(double *state, double *unused, double *out_2230134940547126466) {
  H_29(state, unused, out_2230134940547126466);
}
void car_h_28(double *state, double *unused, double *out_931218495536188861) {
  h_28(state, unused, out_931218495536188861);
}
void car_H_28(double *state, double *unused, double *out_2852264076522404108) {
  H_28(state, unused, out_2852264076522404108);
}
void car_h_31(double *state, double *unused, double *out_6764394447477016699) {
  h_31(state, unused, out_6764394447477016699);
}
void car_H_31(double *state, double *unused, double *out_5166140783381922045) {
  H_31(state, unused, out_5166140783381922045);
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
