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
void err_fun(double *nom_x, double *delta_x, double *out_2692171954789377782) {
   out_2692171954789377782[0] = delta_x[0] + nom_x[0];
   out_2692171954789377782[1] = delta_x[1] + nom_x[1];
   out_2692171954789377782[2] = delta_x[2] + nom_x[2];
   out_2692171954789377782[3] = delta_x[3] + nom_x[3];
   out_2692171954789377782[4] = delta_x[4] + nom_x[4];
   out_2692171954789377782[5] = delta_x[5] + nom_x[5];
   out_2692171954789377782[6] = delta_x[6] + nom_x[6];
   out_2692171954789377782[7] = delta_x[7] + nom_x[7];
   out_2692171954789377782[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1914733276534961923) {
   out_1914733276534961923[0] = -nom_x[0] + true_x[0];
   out_1914733276534961923[1] = -nom_x[1] + true_x[1];
   out_1914733276534961923[2] = -nom_x[2] + true_x[2];
   out_1914733276534961923[3] = -nom_x[3] + true_x[3];
   out_1914733276534961923[4] = -nom_x[4] + true_x[4];
   out_1914733276534961923[5] = -nom_x[5] + true_x[5];
   out_1914733276534961923[6] = -nom_x[6] + true_x[6];
   out_1914733276534961923[7] = -nom_x[7] + true_x[7];
   out_1914733276534961923[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6671367943448713620) {
   out_6671367943448713620[0] = 1.0;
   out_6671367943448713620[1] = 0.0;
   out_6671367943448713620[2] = 0.0;
   out_6671367943448713620[3] = 0.0;
   out_6671367943448713620[4] = 0.0;
   out_6671367943448713620[5] = 0.0;
   out_6671367943448713620[6] = 0.0;
   out_6671367943448713620[7] = 0.0;
   out_6671367943448713620[8] = 0.0;
   out_6671367943448713620[9] = 0.0;
   out_6671367943448713620[10] = 1.0;
   out_6671367943448713620[11] = 0.0;
   out_6671367943448713620[12] = 0.0;
   out_6671367943448713620[13] = 0.0;
   out_6671367943448713620[14] = 0.0;
   out_6671367943448713620[15] = 0.0;
   out_6671367943448713620[16] = 0.0;
   out_6671367943448713620[17] = 0.0;
   out_6671367943448713620[18] = 0.0;
   out_6671367943448713620[19] = 0.0;
   out_6671367943448713620[20] = 1.0;
   out_6671367943448713620[21] = 0.0;
   out_6671367943448713620[22] = 0.0;
   out_6671367943448713620[23] = 0.0;
   out_6671367943448713620[24] = 0.0;
   out_6671367943448713620[25] = 0.0;
   out_6671367943448713620[26] = 0.0;
   out_6671367943448713620[27] = 0.0;
   out_6671367943448713620[28] = 0.0;
   out_6671367943448713620[29] = 0.0;
   out_6671367943448713620[30] = 1.0;
   out_6671367943448713620[31] = 0.0;
   out_6671367943448713620[32] = 0.0;
   out_6671367943448713620[33] = 0.0;
   out_6671367943448713620[34] = 0.0;
   out_6671367943448713620[35] = 0.0;
   out_6671367943448713620[36] = 0.0;
   out_6671367943448713620[37] = 0.0;
   out_6671367943448713620[38] = 0.0;
   out_6671367943448713620[39] = 0.0;
   out_6671367943448713620[40] = 1.0;
   out_6671367943448713620[41] = 0.0;
   out_6671367943448713620[42] = 0.0;
   out_6671367943448713620[43] = 0.0;
   out_6671367943448713620[44] = 0.0;
   out_6671367943448713620[45] = 0.0;
   out_6671367943448713620[46] = 0.0;
   out_6671367943448713620[47] = 0.0;
   out_6671367943448713620[48] = 0.0;
   out_6671367943448713620[49] = 0.0;
   out_6671367943448713620[50] = 1.0;
   out_6671367943448713620[51] = 0.0;
   out_6671367943448713620[52] = 0.0;
   out_6671367943448713620[53] = 0.0;
   out_6671367943448713620[54] = 0.0;
   out_6671367943448713620[55] = 0.0;
   out_6671367943448713620[56] = 0.0;
   out_6671367943448713620[57] = 0.0;
   out_6671367943448713620[58] = 0.0;
   out_6671367943448713620[59] = 0.0;
   out_6671367943448713620[60] = 1.0;
   out_6671367943448713620[61] = 0.0;
   out_6671367943448713620[62] = 0.0;
   out_6671367943448713620[63] = 0.0;
   out_6671367943448713620[64] = 0.0;
   out_6671367943448713620[65] = 0.0;
   out_6671367943448713620[66] = 0.0;
   out_6671367943448713620[67] = 0.0;
   out_6671367943448713620[68] = 0.0;
   out_6671367943448713620[69] = 0.0;
   out_6671367943448713620[70] = 1.0;
   out_6671367943448713620[71] = 0.0;
   out_6671367943448713620[72] = 0.0;
   out_6671367943448713620[73] = 0.0;
   out_6671367943448713620[74] = 0.0;
   out_6671367943448713620[75] = 0.0;
   out_6671367943448713620[76] = 0.0;
   out_6671367943448713620[77] = 0.0;
   out_6671367943448713620[78] = 0.0;
   out_6671367943448713620[79] = 0.0;
   out_6671367943448713620[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_1226257320879959611) {
   out_1226257320879959611[0] = state[0];
   out_1226257320879959611[1] = state[1];
   out_1226257320879959611[2] = state[2];
   out_1226257320879959611[3] = state[3];
   out_1226257320879959611[4] = state[4];
   out_1226257320879959611[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_1226257320879959611[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_1226257320879959611[7] = state[7];
   out_1226257320879959611[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6425880021160056950) {
   out_6425880021160056950[0] = 1;
   out_6425880021160056950[1] = 0;
   out_6425880021160056950[2] = 0;
   out_6425880021160056950[3] = 0;
   out_6425880021160056950[4] = 0;
   out_6425880021160056950[5] = 0;
   out_6425880021160056950[6] = 0;
   out_6425880021160056950[7] = 0;
   out_6425880021160056950[8] = 0;
   out_6425880021160056950[9] = 0;
   out_6425880021160056950[10] = 1;
   out_6425880021160056950[11] = 0;
   out_6425880021160056950[12] = 0;
   out_6425880021160056950[13] = 0;
   out_6425880021160056950[14] = 0;
   out_6425880021160056950[15] = 0;
   out_6425880021160056950[16] = 0;
   out_6425880021160056950[17] = 0;
   out_6425880021160056950[18] = 0;
   out_6425880021160056950[19] = 0;
   out_6425880021160056950[20] = 1;
   out_6425880021160056950[21] = 0;
   out_6425880021160056950[22] = 0;
   out_6425880021160056950[23] = 0;
   out_6425880021160056950[24] = 0;
   out_6425880021160056950[25] = 0;
   out_6425880021160056950[26] = 0;
   out_6425880021160056950[27] = 0;
   out_6425880021160056950[28] = 0;
   out_6425880021160056950[29] = 0;
   out_6425880021160056950[30] = 1;
   out_6425880021160056950[31] = 0;
   out_6425880021160056950[32] = 0;
   out_6425880021160056950[33] = 0;
   out_6425880021160056950[34] = 0;
   out_6425880021160056950[35] = 0;
   out_6425880021160056950[36] = 0;
   out_6425880021160056950[37] = 0;
   out_6425880021160056950[38] = 0;
   out_6425880021160056950[39] = 0;
   out_6425880021160056950[40] = 1;
   out_6425880021160056950[41] = 0;
   out_6425880021160056950[42] = 0;
   out_6425880021160056950[43] = 0;
   out_6425880021160056950[44] = 0;
   out_6425880021160056950[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6425880021160056950[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6425880021160056950[47] = -dt*stiffness_front*state[0]/state[1];
   out_6425880021160056950[48] = -dt*stiffness_front*state[0]/state[1];
   out_6425880021160056950[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6425880021160056950[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6425880021160056950[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6425880021160056950[52] = dt*stiffness_front*state[0]/state[1];
   out_6425880021160056950[53] = -9.8100000000000005*dt;
   out_6425880021160056950[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6425880021160056950[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6425880021160056950[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6425880021160056950[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6425880021160056950[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6425880021160056950[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6425880021160056950[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6425880021160056950[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6425880021160056950[62] = 0;
   out_6425880021160056950[63] = 0;
   out_6425880021160056950[64] = 0;
   out_6425880021160056950[65] = 0;
   out_6425880021160056950[66] = 0;
   out_6425880021160056950[67] = 0;
   out_6425880021160056950[68] = 0;
   out_6425880021160056950[69] = 0;
   out_6425880021160056950[70] = 1;
   out_6425880021160056950[71] = 0;
   out_6425880021160056950[72] = 0;
   out_6425880021160056950[73] = 0;
   out_6425880021160056950[74] = 0;
   out_6425880021160056950[75] = 0;
   out_6425880021160056950[76] = 0;
   out_6425880021160056950[77] = 0;
   out_6425880021160056950[78] = 0;
   out_6425880021160056950[79] = 0;
   out_6425880021160056950[80] = 1;
}
void h_25(double *state, double *unused, double *out_8403245820486378766) {
   out_8403245820486378766[0] = state[6];
}
void H_25(double *state, double *unused, double *out_1767676118264048780) {
   out_1767676118264048780[0] = 0;
   out_1767676118264048780[1] = 0;
   out_1767676118264048780[2] = 0;
   out_1767676118264048780[3] = 0;
   out_1767676118264048780[4] = 0;
   out_1767676118264048780[5] = 0;
   out_1767676118264048780[6] = 1;
   out_1767676118264048780[7] = 0;
   out_1767676118264048780[8] = 0;
}
void h_24(double *state, double *unused, double *out_2732143944240866973) {
   out_2732143944240866973[0] = state[4];
   out_2732143944240866973[1] = state[5];
}
void H_24(double *state, double *unused, double *out_2238133600307387504) {
   out_2238133600307387504[0] = 0;
   out_2238133600307387504[1] = 0;
   out_2238133600307387504[2] = 0;
   out_2238133600307387504[3] = 0;
   out_2238133600307387504[4] = 1;
   out_2238133600307387504[5] = 0;
   out_2238133600307387504[6] = 0;
   out_2238133600307387504[7] = 0;
   out_2238133600307387504[8] = 0;
   out_2238133600307387504[9] = 0;
   out_2238133600307387504[10] = 0;
   out_2238133600307387504[11] = 0;
   out_2238133600307387504[12] = 0;
   out_2238133600307387504[13] = 0;
   out_2238133600307387504[14] = 1;
   out_2238133600307387504[15] = 0;
   out_2238133600307387504[16] = 0;
   out_2238133600307387504[17] = 0;
}
void h_30(double *state, double *unused, double *out_2162225602469123665) {
   out_2162225602469123665[0] = state[4];
}
void H_30(double *state, double *unused, double *out_1897015065407288850) {
   out_1897015065407288850[0] = 0;
   out_1897015065407288850[1] = 0;
   out_1897015065407288850[2] = 0;
   out_1897015065407288850[3] = 0;
   out_1897015065407288850[4] = 1;
   out_1897015065407288850[5] = 0;
   out_1897015065407288850[6] = 0;
   out_1897015065407288850[7] = 0;
   out_1897015065407288850[8] = 0;
}
void h_26(double *state, double *unused, double *out_1075498954112659338) {
   out_1075498954112659338[0] = state[7];
}
void H_26(double *state, double *unused, double *out_5509179437138105004) {
   out_5509179437138105004[0] = 0;
   out_5509179437138105004[1] = 0;
   out_5509179437138105004[2] = 0;
   out_5509179437138105004[3] = 0;
   out_5509179437138105004[4] = 0;
   out_5509179437138105004[5] = 0;
   out_5509179437138105004[6] = 0;
   out_5509179437138105004[7] = 1;
   out_5509179437138105004[8] = 0;
}
void h_27(double *state, double *unused, double *out_9006561705162856283) {
   out_9006561705162856283[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4071778377207713761) {
   out_4071778377207713761[0] = 0;
   out_4071778377207713761[1] = 0;
   out_4071778377207713761[2] = 0;
   out_4071778377207713761[3] = 1;
   out_4071778377207713761[4] = 0;
   out_4071778377207713761[5] = 0;
   out_4071778377207713761[6] = 0;
   out_4071778377207713761[7] = 0;
   out_4071778377207713761[8] = 0;
}
void h_29(double *state, double *unused, double *out_5802732840292672983) {
   out_5802732840292672983[0] = state[1];
}
void H_29(double *state, double *unused, double *out_5785141104077264794) {
   out_5785141104077264794[0] = 0;
   out_5785141104077264794[1] = 1;
   out_5785141104077264794[2] = 0;
   out_5785141104077264794[3] = 0;
   out_5785141104077264794[4] = 0;
   out_5785141104077264794[5] = 0;
   out_5785141104077264794[6] = 0;
   out_5785141104077264794[7] = 0;
   out_5785141104077264794[8] = 0;
}
void h_28(double *state, double *unused, double *out_24592533156015518) {
   out_24592533156015518[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3821510832511938543) {
   out_3821510832511938543[0] = 1;
   out_3821510832511938543[1] = 0;
   out_3821510832511938543[2] = 0;
   out_3821510832511938543[3] = 0;
   out_3821510832511938543[4] = 0;
   out_3821510832511938543[5] = 0;
   out_3821510832511938543[6] = 0;
   out_3821510832511938543[7] = 0;
   out_3821510832511938543[8] = 0;
}
void h_31(double *state, double *unused, double *out_5455519830130893805) {
   out_5455519830130893805[0] = state[8];
}
void H_31(double *state, double *unused, double *out_1737030156387088352) {
   out_1737030156387088352[0] = 0;
   out_1737030156387088352[1] = 0;
   out_1737030156387088352[2] = 0;
   out_1737030156387088352[3] = 0;
   out_1737030156387088352[4] = 0;
   out_1737030156387088352[5] = 0;
   out_1737030156387088352[6] = 0;
   out_1737030156387088352[7] = 0;
   out_1737030156387088352[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_2692171954789377782) {
  err_fun(nom_x, delta_x, out_2692171954789377782);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1914733276534961923) {
  inv_err_fun(nom_x, true_x, out_1914733276534961923);
}
void car_H_mod_fun(double *state, double *out_6671367943448713620) {
  H_mod_fun(state, out_6671367943448713620);
}
void car_f_fun(double *state, double dt, double *out_1226257320879959611) {
  f_fun(state,  dt, out_1226257320879959611);
}
void car_F_fun(double *state, double dt, double *out_6425880021160056950) {
  F_fun(state,  dt, out_6425880021160056950);
}
void car_h_25(double *state, double *unused, double *out_8403245820486378766) {
  h_25(state, unused, out_8403245820486378766);
}
void car_H_25(double *state, double *unused, double *out_1767676118264048780) {
  H_25(state, unused, out_1767676118264048780);
}
void car_h_24(double *state, double *unused, double *out_2732143944240866973) {
  h_24(state, unused, out_2732143944240866973);
}
void car_H_24(double *state, double *unused, double *out_2238133600307387504) {
  H_24(state, unused, out_2238133600307387504);
}
void car_h_30(double *state, double *unused, double *out_2162225602469123665) {
  h_30(state, unused, out_2162225602469123665);
}
void car_H_30(double *state, double *unused, double *out_1897015065407288850) {
  H_30(state, unused, out_1897015065407288850);
}
void car_h_26(double *state, double *unused, double *out_1075498954112659338) {
  h_26(state, unused, out_1075498954112659338);
}
void car_H_26(double *state, double *unused, double *out_5509179437138105004) {
  H_26(state, unused, out_5509179437138105004);
}
void car_h_27(double *state, double *unused, double *out_9006561705162856283) {
  h_27(state, unused, out_9006561705162856283);
}
void car_H_27(double *state, double *unused, double *out_4071778377207713761) {
  H_27(state, unused, out_4071778377207713761);
}
void car_h_29(double *state, double *unused, double *out_5802732840292672983) {
  h_29(state, unused, out_5802732840292672983);
}
void car_H_29(double *state, double *unused, double *out_5785141104077264794) {
  H_29(state, unused, out_5785141104077264794);
}
void car_h_28(double *state, double *unused, double *out_24592533156015518) {
  h_28(state, unused, out_24592533156015518);
}
void car_H_28(double *state, double *unused, double *out_3821510832511938543) {
  H_28(state, unused, out_3821510832511938543);
}
void car_h_31(double *state, double *unused, double *out_5455519830130893805) {
  h_31(state, unused, out_5455519830130893805);
}
void car_H_31(double *state, double *unused, double *out_1737030156387088352) {
  H_31(state, unused, out_1737030156387088352);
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
