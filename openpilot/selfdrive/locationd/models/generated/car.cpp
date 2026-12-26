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
void err_fun(double *nom_x, double *delta_x, double *out_1828779244097081357) {
   out_1828779244097081357[0] = delta_x[0] + nom_x[0];
   out_1828779244097081357[1] = delta_x[1] + nom_x[1];
   out_1828779244097081357[2] = delta_x[2] + nom_x[2];
   out_1828779244097081357[3] = delta_x[3] + nom_x[3];
   out_1828779244097081357[4] = delta_x[4] + nom_x[4];
   out_1828779244097081357[5] = delta_x[5] + nom_x[5];
   out_1828779244097081357[6] = delta_x[6] + nom_x[6];
   out_1828779244097081357[7] = delta_x[7] + nom_x[7];
   out_1828779244097081357[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8369708831822828534) {
   out_8369708831822828534[0] = -nom_x[0] + true_x[0];
   out_8369708831822828534[1] = -nom_x[1] + true_x[1];
   out_8369708831822828534[2] = -nom_x[2] + true_x[2];
   out_8369708831822828534[3] = -nom_x[3] + true_x[3];
   out_8369708831822828534[4] = -nom_x[4] + true_x[4];
   out_8369708831822828534[5] = -nom_x[5] + true_x[5];
   out_8369708831822828534[6] = -nom_x[6] + true_x[6];
   out_8369708831822828534[7] = -nom_x[7] + true_x[7];
   out_8369708831822828534[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7075659612903974473) {
   out_7075659612903974473[0] = 1.0;
   out_7075659612903974473[1] = 0.0;
   out_7075659612903974473[2] = 0.0;
   out_7075659612903974473[3] = 0.0;
   out_7075659612903974473[4] = 0.0;
   out_7075659612903974473[5] = 0.0;
   out_7075659612903974473[6] = 0.0;
   out_7075659612903974473[7] = 0.0;
   out_7075659612903974473[8] = 0.0;
   out_7075659612903974473[9] = 0.0;
   out_7075659612903974473[10] = 1.0;
   out_7075659612903974473[11] = 0.0;
   out_7075659612903974473[12] = 0.0;
   out_7075659612903974473[13] = 0.0;
   out_7075659612903974473[14] = 0.0;
   out_7075659612903974473[15] = 0.0;
   out_7075659612903974473[16] = 0.0;
   out_7075659612903974473[17] = 0.0;
   out_7075659612903974473[18] = 0.0;
   out_7075659612903974473[19] = 0.0;
   out_7075659612903974473[20] = 1.0;
   out_7075659612903974473[21] = 0.0;
   out_7075659612903974473[22] = 0.0;
   out_7075659612903974473[23] = 0.0;
   out_7075659612903974473[24] = 0.0;
   out_7075659612903974473[25] = 0.0;
   out_7075659612903974473[26] = 0.0;
   out_7075659612903974473[27] = 0.0;
   out_7075659612903974473[28] = 0.0;
   out_7075659612903974473[29] = 0.0;
   out_7075659612903974473[30] = 1.0;
   out_7075659612903974473[31] = 0.0;
   out_7075659612903974473[32] = 0.0;
   out_7075659612903974473[33] = 0.0;
   out_7075659612903974473[34] = 0.0;
   out_7075659612903974473[35] = 0.0;
   out_7075659612903974473[36] = 0.0;
   out_7075659612903974473[37] = 0.0;
   out_7075659612903974473[38] = 0.0;
   out_7075659612903974473[39] = 0.0;
   out_7075659612903974473[40] = 1.0;
   out_7075659612903974473[41] = 0.0;
   out_7075659612903974473[42] = 0.0;
   out_7075659612903974473[43] = 0.0;
   out_7075659612903974473[44] = 0.0;
   out_7075659612903974473[45] = 0.0;
   out_7075659612903974473[46] = 0.0;
   out_7075659612903974473[47] = 0.0;
   out_7075659612903974473[48] = 0.0;
   out_7075659612903974473[49] = 0.0;
   out_7075659612903974473[50] = 1.0;
   out_7075659612903974473[51] = 0.0;
   out_7075659612903974473[52] = 0.0;
   out_7075659612903974473[53] = 0.0;
   out_7075659612903974473[54] = 0.0;
   out_7075659612903974473[55] = 0.0;
   out_7075659612903974473[56] = 0.0;
   out_7075659612903974473[57] = 0.0;
   out_7075659612903974473[58] = 0.0;
   out_7075659612903974473[59] = 0.0;
   out_7075659612903974473[60] = 1.0;
   out_7075659612903974473[61] = 0.0;
   out_7075659612903974473[62] = 0.0;
   out_7075659612903974473[63] = 0.0;
   out_7075659612903974473[64] = 0.0;
   out_7075659612903974473[65] = 0.0;
   out_7075659612903974473[66] = 0.0;
   out_7075659612903974473[67] = 0.0;
   out_7075659612903974473[68] = 0.0;
   out_7075659612903974473[69] = 0.0;
   out_7075659612903974473[70] = 1.0;
   out_7075659612903974473[71] = 0.0;
   out_7075659612903974473[72] = 0.0;
   out_7075659612903974473[73] = 0.0;
   out_7075659612903974473[74] = 0.0;
   out_7075659612903974473[75] = 0.0;
   out_7075659612903974473[76] = 0.0;
   out_7075659612903974473[77] = 0.0;
   out_7075659612903974473[78] = 0.0;
   out_7075659612903974473[79] = 0.0;
   out_7075659612903974473[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_4048382075813964895) {
   out_4048382075813964895[0] = state[0];
   out_4048382075813964895[1] = state[1];
   out_4048382075813964895[2] = state[2];
   out_4048382075813964895[3] = state[3];
   out_4048382075813964895[4] = state[4];
   out_4048382075813964895[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_4048382075813964895[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_4048382075813964895[7] = state[7];
   out_4048382075813964895[8] = state[8];
}
void F_fun(double *state, double dt, double *out_1578410709970372059) {
   out_1578410709970372059[0] = 1;
   out_1578410709970372059[1] = 0;
   out_1578410709970372059[2] = 0;
   out_1578410709970372059[3] = 0;
   out_1578410709970372059[4] = 0;
   out_1578410709970372059[5] = 0;
   out_1578410709970372059[6] = 0;
   out_1578410709970372059[7] = 0;
   out_1578410709970372059[8] = 0;
   out_1578410709970372059[9] = 0;
   out_1578410709970372059[10] = 1;
   out_1578410709970372059[11] = 0;
   out_1578410709970372059[12] = 0;
   out_1578410709970372059[13] = 0;
   out_1578410709970372059[14] = 0;
   out_1578410709970372059[15] = 0;
   out_1578410709970372059[16] = 0;
   out_1578410709970372059[17] = 0;
   out_1578410709970372059[18] = 0;
   out_1578410709970372059[19] = 0;
   out_1578410709970372059[20] = 1;
   out_1578410709970372059[21] = 0;
   out_1578410709970372059[22] = 0;
   out_1578410709970372059[23] = 0;
   out_1578410709970372059[24] = 0;
   out_1578410709970372059[25] = 0;
   out_1578410709970372059[26] = 0;
   out_1578410709970372059[27] = 0;
   out_1578410709970372059[28] = 0;
   out_1578410709970372059[29] = 0;
   out_1578410709970372059[30] = 1;
   out_1578410709970372059[31] = 0;
   out_1578410709970372059[32] = 0;
   out_1578410709970372059[33] = 0;
   out_1578410709970372059[34] = 0;
   out_1578410709970372059[35] = 0;
   out_1578410709970372059[36] = 0;
   out_1578410709970372059[37] = 0;
   out_1578410709970372059[38] = 0;
   out_1578410709970372059[39] = 0;
   out_1578410709970372059[40] = 1;
   out_1578410709970372059[41] = 0;
   out_1578410709970372059[42] = 0;
   out_1578410709970372059[43] = 0;
   out_1578410709970372059[44] = 0;
   out_1578410709970372059[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_1578410709970372059[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_1578410709970372059[47] = -dt*stiffness_front*state[0]/state[1];
   out_1578410709970372059[48] = -dt*stiffness_front*state[0]/state[1];
   out_1578410709970372059[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_1578410709970372059[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_1578410709970372059[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_1578410709970372059[52] = dt*stiffness_front*state[0]/state[1];
   out_1578410709970372059[53] = -9.8100000000000005*dt;
   out_1578410709970372059[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_1578410709970372059[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_1578410709970372059[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1578410709970372059[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1578410709970372059[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_1578410709970372059[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_1578410709970372059[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_1578410709970372059[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1578410709970372059[62] = 0;
   out_1578410709970372059[63] = 0;
   out_1578410709970372059[64] = 0;
   out_1578410709970372059[65] = 0;
   out_1578410709970372059[66] = 0;
   out_1578410709970372059[67] = 0;
   out_1578410709970372059[68] = 0;
   out_1578410709970372059[69] = 0;
   out_1578410709970372059[70] = 1;
   out_1578410709970372059[71] = 0;
   out_1578410709970372059[72] = 0;
   out_1578410709970372059[73] = 0;
   out_1578410709970372059[74] = 0;
   out_1578410709970372059[75] = 0;
   out_1578410709970372059[76] = 0;
   out_1578410709970372059[77] = 0;
   out_1578410709970372059[78] = 0;
   out_1578410709970372059[79] = 0;
   out_1578410709970372059[80] = 1;
}
void h_25(double *state, double *unused, double *out_274727746251140629) {
   out_274727746251140629[0] = state[6];
}
void H_25(double *state, double *unused, double *out_6467392635620912303) {
   out_6467392635620912303[0] = 0;
   out_6467392635620912303[1] = 0;
   out_6467392635620912303[2] = 0;
   out_6467392635620912303[3] = 0;
   out_6467392635620912303[4] = 0;
   out_6467392635620912303[5] = 0;
   out_6467392635620912303[6] = 1;
   out_6467392635620912303[7] = 0;
   out_6467392635620912303[8] = 0;
}
void h_24(double *state, double *unused, double *out_5893475722669335443) {
   out_5893475722669335443[0] = state[4];
   out_5893475722669335443[1] = state[5];
}
void H_24(double *state, double *unused, double *out_108179170970605798) {
   out_108179170970605798[0] = 0;
   out_108179170970605798[1] = 0;
   out_108179170970605798[2] = 0;
   out_108179170970605798[3] = 0;
   out_108179170970605798[4] = 1;
   out_108179170970605798[5] = 0;
   out_108179170970605798[6] = 0;
   out_108179170970605798[7] = 0;
   out_108179170970605798[8] = 0;
   out_108179170970605798[9] = 0;
   out_108179170970605798[10] = 0;
   out_108179170970605798[11] = 0;
   out_108179170970605798[12] = 0;
   out_108179170970605798[13] = 0;
   out_108179170970605798[14] = 1;
   out_108179170970605798[15] = 0;
   out_108179170970605798[16] = 0;
   out_108179170970605798[17] = 0;
}
void h_30(double *state, double *unused, double *out_3067919476122284297) {
   out_3067919476122284297[0] = state[4];
}
void H_30(double *state, double *unused, double *out_449297705870704452) {
   out_449297705870704452[0] = 0;
   out_449297705870704452[1] = 0;
   out_449297705870704452[2] = 0;
   out_449297705870704452[3] = 0;
   out_449297705870704452[4] = 1;
   out_449297705870704452[5] = 0;
   out_449297705870704452[6] = 0;
   out_449297705870704452[7] = 0;
   out_449297705870704452[8] = 0;
}
void h_26(double *state, double *unused, double *out_8979783080173418173) {
   out_8979783080173418173[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8237848119214583089) {
   out_8237848119214583089[0] = 0;
   out_8237848119214583089[1] = 0;
   out_8237848119214583089[2] = 0;
   out_8237848119214583089[3] = 0;
   out_8237848119214583089[4] = 0;
   out_8237848119214583089[5] = 0;
   out_8237848119214583089[6] = 0;
   out_8237848119214583089[7] = 1;
   out_8237848119214583089[8] = 0;
}
void h_27(double *state, double *unused, double *out_1102277579102097448) {
   out_1102277579102097448[0] = state[3];
}
void H_27(double *state, double *unused, double *out_1725465605929720459) {
   out_1725465605929720459[0] = 0;
   out_1725465605929720459[1] = 0;
   out_1725465605929720459[2] = 0;
   out_1725465605929720459[3] = 1;
   out_1725465605929720459[4] = 0;
   out_1725465605929720459[5] = 0;
   out_1725465605929720459[6] = 0;
   out_1725465605929720459[7] = 0;
   out_1725465605929720459[8] = 0;
}
void h_29(double *state, double *unused, double *out_6660987677718574993) {
   out_6660987677718574993[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3438828332799271492) {
   out_3438828332799271492[0] = 0;
   out_3438828332799271492[1] = 1;
   out_3438828332799271492[2] = 0;
   out_3438828332799271492[3] = 0;
   out_3438828332799271492[4] = 0;
   out_3438828332799271492[5] = 0;
   out_3438828332799271492[6] = 0;
   out_3438828332799271492[7] = 0;
   out_3438828332799271492[8] = 0;
}
void h_28(double *state, double *unused, double *out_6980563066660812536) {
   out_6980563066660812536[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8521227349868802066) {
   out_8521227349868802066[0] = 1;
   out_8521227349868802066[1] = 0;
   out_8521227349868802066[2] = 0;
   out_8521227349868802066[3] = 0;
   out_8521227349868802066[4] = 0;
   out_8521227349868802066[5] = 0;
   out_8521227349868802066[6] = 0;
   out_8521227349868802066[7] = 0;
   out_8521227349868802066[8] = 0;
}
void h_31(double *state, double *unused, double *out_3362721782002881721) {
   out_3362721782002881721[0] = state[8];
}
void H_31(double *state, double *unused, double *out_6436746673743951875) {
   out_6436746673743951875[0] = 0;
   out_6436746673743951875[1] = 0;
   out_6436746673743951875[2] = 0;
   out_6436746673743951875[3] = 0;
   out_6436746673743951875[4] = 0;
   out_6436746673743951875[5] = 0;
   out_6436746673743951875[6] = 0;
   out_6436746673743951875[7] = 0;
   out_6436746673743951875[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_1828779244097081357) {
  err_fun(nom_x, delta_x, out_1828779244097081357);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8369708831822828534) {
  inv_err_fun(nom_x, true_x, out_8369708831822828534);
}
void car_H_mod_fun(double *state, double *out_7075659612903974473) {
  H_mod_fun(state, out_7075659612903974473);
}
void car_f_fun(double *state, double dt, double *out_4048382075813964895) {
  f_fun(state,  dt, out_4048382075813964895);
}
void car_F_fun(double *state, double dt, double *out_1578410709970372059) {
  F_fun(state,  dt, out_1578410709970372059);
}
void car_h_25(double *state, double *unused, double *out_274727746251140629) {
  h_25(state, unused, out_274727746251140629);
}
void car_H_25(double *state, double *unused, double *out_6467392635620912303) {
  H_25(state, unused, out_6467392635620912303);
}
void car_h_24(double *state, double *unused, double *out_5893475722669335443) {
  h_24(state, unused, out_5893475722669335443);
}
void car_H_24(double *state, double *unused, double *out_108179170970605798) {
  H_24(state, unused, out_108179170970605798);
}
void car_h_30(double *state, double *unused, double *out_3067919476122284297) {
  h_30(state, unused, out_3067919476122284297);
}
void car_H_30(double *state, double *unused, double *out_449297705870704452) {
  H_30(state, unused, out_449297705870704452);
}
void car_h_26(double *state, double *unused, double *out_8979783080173418173) {
  h_26(state, unused, out_8979783080173418173);
}
void car_H_26(double *state, double *unused, double *out_8237848119214583089) {
  H_26(state, unused, out_8237848119214583089);
}
void car_h_27(double *state, double *unused, double *out_1102277579102097448) {
  h_27(state, unused, out_1102277579102097448);
}
void car_H_27(double *state, double *unused, double *out_1725465605929720459) {
  H_27(state, unused, out_1725465605929720459);
}
void car_h_29(double *state, double *unused, double *out_6660987677718574993) {
  h_29(state, unused, out_6660987677718574993);
}
void car_H_29(double *state, double *unused, double *out_3438828332799271492) {
  H_29(state, unused, out_3438828332799271492);
}
void car_h_28(double *state, double *unused, double *out_6980563066660812536) {
  h_28(state, unused, out_6980563066660812536);
}
void car_H_28(double *state, double *unused, double *out_8521227349868802066) {
  H_28(state, unused, out_8521227349868802066);
}
void car_h_31(double *state, double *unused, double *out_3362721782002881721) {
  h_31(state, unused, out_3362721782002881721);
}
void car_H_31(double *state, double *unused, double *out_6436746673743951875) {
  H_31(state, unused, out_6436746673743951875);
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
