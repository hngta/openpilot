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
void err_fun(double *nom_x, double *delta_x, double *out_2371237597708807049) {
   out_2371237597708807049[0] = delta_x[0] + nom_x[0];
   out_2371237597708807049[1] = delta_x[1] + nom_x[1];
   out_2371237597708807049[2] = delta_x[2] + nom_x[2];
   out_2371237597708807049[3] = delta_x[3] + nom_x[3];
   out_2371237597708807049[4] = delta_x[4] + nom_x[4];
   out_2371237597708807049[5] = delta_x[5] + nom_x[5];
   out_2371237597708807049[6] = delta_x[6] + nom_x[6];
   out_2371237597708807049[7] = delta_x[7] + nom_x[7];
   out_2371237597708807049[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3578436975907153712) {
   out_3578436975907153712[0] = -nom_x[0] + true_x[0];
   out_3578436975907153712[1] = -nom_x[1] + true_x[1];
   out_3578436975907153712[2] = -nom_x[2] + true_x[2];
   out_3578436975907153712[3] = -nom_x[3] + true_x[3];
   out_3578436975907153712[4] = -nom_x[4] + true_x[4];
   out_3578436975907153712[5] = -nom_x[5] + true_x[5];
   out_3578436975907153712[6] = -nom_x[6] + true_x[6];
   out_3578436975907153712[7] = -nom_x[7] + true_x[7];
   out_3578436975907153712[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_5858668852549432818) {
   out_5858668852549432818[0] = 1.0;
   out_5858668852549432818[1] = 0.0;
   out_5858668852549432818[2] = 0.0;
   out_5858668852549432818[3] = 0.0;
   out_5858668852549432818[4] = 0.0;
   out_5858668852549432818[5] = 0.0;
   out_5858668852549432818[6] = 0.0;
   out_5858668852549432818[7] = 0.0;
   out_5858668852549432818[8] = 0.0;
   out_5858668852549432818[9] = 0.0;
   out_5858668852549432818[10] = 1.0;
   out_5858668852549432818[11] = 0.0;
   out_5858668852549432818[12] = 0.0;
   out_5858668852549432818[13] = 0.0;
   out_5858668852549432818[14] = 0.0;
   out_5858668852549432818[15] = 0.0;
   out_5858668852549432818[16] = 0.0;
   out_5858668852549432818[17] = 0.0;
   out_5858668852549432818[18] = 0.0;
   out_5858668852549432818[19] = 0.0;
   out_5858668852549432818[20] = 1.0;
   out_5858668852549432818[21] = 0.0;
   out_5858668852549432818[22] = 0.0;
   out_5858668852549432818[23] = 0.0;
   out_5858668852549432818[24] = 0.0;
   out_5858668852549432818[25] = 0.0;
   out_5858668852549432818[26] = 0.0;
   out_5858668852549432818[27] = 0.0;
   out_5858668852549432818[28] = 0.0;
   out_5858668852549432818[29] = 0.0;
   out_5858668852549432818[30] = 1.0;
   out_5858668852549432818[31] = 0.0;
   out_5858668852549432818[32] = 0.0;
   out_5858668852549432818[33] = 0.0;
   out_5858668852549432818[34] = 0.0;
   out_5858668852549432818[35] = 0.0;
   out_5858668852549432818[36] = 0.0;
   out_5858668852549432818[37] = 0.0;
   out_5858668852549432818[38] = 0.0;
   out_5858668852549432818[39] = 0.0;
   out_5858668852549432818[40] = 1.0;
   out_5858668852549432818[41] = 0.0;
   out_5858668852549432818[42] = 0.0;
   out_5858668852549432818[43] = 0.0;
   out_5858668852549432818[44] = 0.0;
   out_5858668852549432818[45] = 0.0;
   out_5858668852549432818[46] = 0.0;
   out_5858668852549432818[47] = 0.0;
   out_5858668852549432818[48] = 0.0;
   out_5858668852549432818[49] = 0.0;
   out_5858668852549432818[50] = 1.0;
   out_5858668852549432818[51] = 0.0;
   out_5858668852549432818[52] = 0.0;
   out_5858668852549432818[53] = 0.0;
   out_5858668852549432818[54] = 0.0;
   out_5858668852549432818[55] = 0.0;
   out_5858668852549432818[56] = 0.0;
   out_5858668852549432818[57] = 0.0;
   out_5858668852549432818[58] = 0.0;
   out_5858668852549432818[59] = 0.0;
   out_5858668852549432818[60] = 1.0;
   out_5858668852549432818[61] = 0.0;
   out_5858668852549432818[62] = 0.0;
   out_5858668852549432818[63] = 0.0;
   out_5858668852549432818[64] = 0.0;
   out_5858668852549432818[65] = 0.0;
   out_5858668852549432818[66] = 0.0;
   out_5858668852549432818[67] = 0.0;
   out_5858668852549432818[68] = 0.0;
   out_5858668852549432818[69] = 0.0;
   out_5858668852549432818[70] = 1.0;
   out_5858668852549432818[71] = 0.0;
   out_5858668852549432818[72] = 0.0;
   out_5858668852549432818[73] = 0.0;
   out_5858668852549432818[74] = 0.0;
   out_5858668852549432818[75] = 0.0;
   out_5858668852549432818[76] = 0.0;
   out_5858668852549432818[77] = 0.0;
   out_5858668852549432818[78] = 0.0;
   out_5858668852549432818[79] = 0.0;
   out_5858668852549432818[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6961825827899324871) {
   out_6961825827899324871[0] = state[0];
   out_6961825827899324871[1] = state[1];
   out_6961825827899324871[2] = state[2];
   out_6961825827899324871[3] = state[3];
   out_6961825827899324871[4] = state[4];
   out_6961825827899324871[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6961825827899324871[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6961825827899324871[7] = state[7];
   out_6961825827899324871[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6323479028335029611) {
   out_6323479028335029611[0] = 1;
   out_6323479028335029611[1] = 0;
   out_6323479028335029611[2] = 0;
   out_6323479028335029611[3] = 0;
   out_6323479028335029611[4] = 0;
   out_6323479028335029611[5] = 0;
   out_6323479028335029611[6] = 0;
   out_6323479028335029611[7] = 0;
   out_6323479028335029611[8] = 0;
   out_6323479028335029611[9] = 0;
   out_6323479028335029611[10] = 1;
   out_6323479028335029611[11] = 0;
   out_6323479028335029611[12] = 0;
   out_6323479028335029611[13] = 0;
   out_6323479028335029611[14] = 0;
   out_6323479028335029611[15] = 0;
   out_6323479028335029611[16] = 0;
   out_6323479028335029611[17] = 0;
   out_6323479028335029611[18] = 0;
   out_6323479028335029611[19] = 0;
   out_6323479028335029611[20] = 1;
   out_6323479028335029611[21] = 0;
   out_6323479028335029611[22] = 0;
   out_6323479028335029611[23] = 0;
   out_6323479028335029611[24] = 0;
   out_6323479028335029611[25] = 0;
   out_6323479028335029611[26] = 0;
   out_6323479028335029611[27] = 0;
   out_6323479028335029611[28] = 0;
   out_6323479028335029611[29] = 0;
   out_6323479028335029611[30] = 1;
   out_6323479028335029611[31] = 0;
   out_6323479028335029611[32] = 0;
   out_6323479028335029611[33] = 0;
   out_6323479028335029611[34] = 0;
   out_6323479028335029611[35] = 0;
   out_6323479028335029611[36] = 0;
   out_6323479028335029611[37] = 0;
   out_6323479028335029611[38] = 0;
   out_6323479028335029611[39] = 0;
   out_6323479028335029611[40] = 1;
   out_6323479028335029611[41] = 0;
   out_6323479028335029611[42] = 0;
   out_6323479028335029611[43] = 0;
   out_6323479028335029611[44] = 0;
   out_6323479028335029611[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6323479028335029611[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6323479028335029611[47] = -dt*stiffness_front*state[0]/state[1];
   out_6323479028335029611[48] = -dt*stiffness_front*state[0]/state[1];
   out_6323479028335029611[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6323479028335029611[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6323479028335029611[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6323479028335029611[52] = dt*stiffness_front*state[0]/state[1];
   out_6323479028335029611[53] = -9.8100000000000005*dt;
   out_6323479028335029611[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6323479028335029611[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6323479028335029611[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6323479028335029611[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6323479028335029611[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6323479028335029611[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6323479028335029611[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6323479028335029611[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6323479028335029611[62] = 0;
   out_6323479028335029611[63] = 0;
   out_6323479028335029611[64] = 0;
   out_6323479028335029611[65] = 0;
   out_6323479028335029611[66] = 0;
   out_6323479028335029611[67] = 0;
   out_6323479028335029611[68] = 0;
   out_6323479028335029611[69] = 0;
   out_6323479028335029611[70] = 1;
   out_6323479028335029611[71] = 0;
   out_6323479028335029611[72] = 0;
   out_6323479028335029611[73] = 0;
   out_6323479028335029611[74] = 0;
   out_6323479028335029611[75] = 0;
   out_6323479028335029611[76] = 0;
   out_6323479028335029611[77] = 0;
   out_6323479028335029611[78] = 0;
   out_6323479028335029611[79] = 0;
   out_6323479028335029611[80] = 1;
}
void h_25(double *state, double *unused, double *out_3957575964878650061) {
   out_3957575964878650061[0] = state[6];
}
void H_25(double *state, double *unused, double *out_4666737188186258993) {
   out_4666737188186258993[0] = 0;
   out_4666737188186258993[1] = 0;
   out_4666737188186258993[2] = 0;
   out_4666737188186258993[3] = 0;
   out_4666737188186258993[4] = 0;
   out_4666737188186258993[5] = 0;
   out_4666737188186258993[6] = 1;
   out_4666737188186258993[7] = 0;
   out_4666737188186258993[8] = 0;
}
void h_24(double *state, double *unused, double *out_552172887852339066) {
   out_552172887852339066[0] = state[4];
   out_552172887852339066[1] = state[5];
}
void H_24(double *state, double *unused, double *out_1108811589383935857) {
   out_1108811589383935857[0] = 0;
   out_1108811589383935857[1] = 0;
   out_1108811589383935857[2] = 0;
   out_1108811589383935857[3] = 0;
   out_1108811589383935857[4] = 1;
   out_1108811589383935857[5] = 0;
   out_1108811589383935857[6] = 0;
   out_1108811589383935857[7] = 0;
   out_1108811589383935857[8] = 0;
   out_1108811589383935857[9] = 0;
   out_1108811589383935857[10] = 0;
   out_1108811589383935857[11] = 0;
   out_1108811589383935857[12] = 0;
   out_1108811589383935857[13] = 0;
   out_1108811589383935857[14] = 1;
   out_1108811589383935857[15] = 0;
   out_1108811589383935857[16] = 0;
   out_1108811589383935857[17] = 0;
}
void h_30(double *state, double *unused, double *out_7718332882480550619) {
   out_7718332882480550619[0] = state[4];
}
void H_30(double *state, double *unused, double *out_9194433518313867191) {
   out_9194433518313867191[0] = 0;
   out_9194433518313867191[1] = 0;
   out_9194433518313867191[2] = 0;
   out_9194433518313867191[3] = 0;
   out_9194433518313867191[4] = 1;
   out_9194433518313867191[5] = 0;
   out_9194433518313867191[6] = 0;
   out_9194433518313867191[7] = 0;
   out_9194433518313867191[8] = 0;
}
void h_26(double *state, double *unused, double *out_1077976581785446521) {
   out_1077976581785446521[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8408240507060315217) {
   out_8408240507060315217[0] = 0;
   out_8408240507060315217[1] = 0;
   out_8408240507060315217[2] = 0;
   out_8408240507060315217[3] = 0;
   out_8408240507060315217[4] = 0;
   out_8408240507060315217[5] = 0;
   out_8408240507060315217[6] = 0;
   out_8408240507060315217[7] = 1;
   out_8408240507060315217[8] = 0;
}
void h_27(double *state, double *unused, double *out_2834667008753081718) {
   out_2834667008753081718[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7077547243595259514) {
   out_7077547243595259514[0] = 0;
   out_7077547243595259514[1] = 0;
   out_7077547243595259514[2] = 0;
   out_7077547243595259514[3] = 1;
   out_7077547243595259514[4] = 0;
   out_7077547243595259514[5] = 0;
   out_7077547243595259514[6] = 0;
   out_7077547243595259514[7] = 0;
   out_7077547243595259514[8] = 0;
}
void h_29(double *state, double *unused, double *out_6303050275930769464) {
   out_6303050275930769464[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8684202173999475007) {
   out_8684202173999475007[0] = 0;
   out_8684202173999475007[1] = 1;
   out_8684202173999475007[2] = 0;
   out_8684202173999475007[3] = 0;
   out_8684202173999475007[4] = 0;
   out_8684202173999475007[5] = 0;
   out_8684202173999475007[6] = 0;
   out_8684202173999475007[7] = 0;
   out_8684202173999475007[8] = 0;
}
void h_28(double *state, double *unused, double *out_7836340276413927363) {
   out_7836340276413927363[0] = state[0];
}
void H_28(double *state, double *unused, double *out_6720571902434148756) {
   out_6720571902434148756[0] = 1;
   out_6720571902434148756[1] = 0;
   out_6720571902434148756[2] = 0;
   out_6720571902434148756[3] = 0;
   out_6720571902434148756[4] = 0;
   out_6720571902434148756[5] = 0;
   out_6720571902434148756[6] = 0;
   out_6720571902434148756[7] = 0;
   out_6720571902434148756[8] = 0;
}
void h_31(double *state, double *unused, double *out_5596258997912908514) {
   out_5596258997912908514[0] = state[8];
}
void H_31(double *state, double *unused, double *out_9034448609293666693) {
   out_9034448609293666693[0] = 0;
   out_9034448609293666693[1] = 0;
   out_9034448609293666693[2] = 0;
   out_9034448609293666693[3] = 0;
   out_9034448609293666693[4] = 0;
   out_9034448609293666693[5] = 0;
   out_9034448609293666693[6] = 0;
   out_9034448609293666693[7] = 0;
   out_9034448609293666693[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_2371237597708807049) {
  err_fun(nom_x, delta_x, out_2371237597708807049);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3578436975907153712) {
  inv_err_fun(nom_x, true_x, out_3578436975907153712);
}
void car_H_mod_fun(double *state, double *out_5858668852549432818) {
  H_mod_fun(state, out_5858668852549432818);
}
void car_f_fun(double *state, double dt, double *out_6961825827899324871) {
  f_fun(state,  dt, out_6961825827899324871);
}
void car_F_fun(double *state, double dt, double *out_6323479028335029611) {
  F_fun(state,  dt, out_6323479028335029611);
}
void car_h_25(double *state, double *unused, double *out_3957575964878650061) {
  h_25(state, unused, out_3957575964878650061);
}
void car_H_25(double *state, double *unused, double *out_4666737188186258993) {
  H_25(state, unused, out_4666737188186258993);
}
void car_h_24(double *state, double *unused, double *out_552172887852339066) {
  h_24(state, unused, out_552172887852339066);
}
void car_H_24(double *state, double *unused, double *out_1108811589383935857) {
  H_24(state, unused, out_1108811589383935857);
}
void car_h_30(double *state, double *unused, double *out_7718332882480550619) {
  h_30(state, unused, out_7718332882480550619);
}
void car_H_30(double *state, double *unused, double *out_9194433518313867191) {
  H_30(state, unused, out_9194433518313867191);
}
void car_h_26(double *state, double *unused, double *out_1077976581785446521) {
  h_26(state, unused, out_1077976581785446521);
}
void car_H_26(double *state, double *unused, double *out_8408240507060315217) {
  H_26(state, unused, out_8408240507060315217);
}
void car_h_27(double *state, double *unused, double *out_2834667008753081718) {
  h_27(state, unused, out_2834667008753081718);
}
void car_H_27(double *state, double *unused, double *out_7077547243595259514) {
  H_27(state, unused, out_7077547243595259514);
}
void car_h_29(double *state, double *unused, double *out_6303050275930769464) {
  h_29(state, unused, out_6303050275930769464);
}
void car_H_29(double *state, double *unused, double *out_8684202173999475007) {
  H_29(state, unused, out_8684202173999475007);
}
void car_h_28(double *state, double *unused, double *out_7836340276413927363) {
  h_28(state, unused, out_7836340276413927363);
}
void car_H_28(double *state, double *unused, double *out_6720571902434148756) {
  H_28(state, unused, out_6720571902434148756);
}
void car_h_31(double *state, double *unused, double *out_5596258997912908514) {
  h_31(state, unused, out_5596258997912908514);
}
void car_H_31(double *state, double *unused, double *out_9034448609293666693) {
  H_31(state, unused, out_9034448609293666693);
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
