#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_803573697386198460) {
   out_803573697386198460[0] = delta_x[0] + nom_x[0];
   out_803573697386198460[1] = delta_x[1] + nom_x[1];
   out_803573697386198460[2] = delta_x[2] + nom_x[2];
   out_803573697386198460[3] = delta_x[3] + nom_x[3];
   out_803573697386198460[4] = delta_x[4] + nom_x[4];
   out_803573697386198460[5] = delta_x[5] + nom_x[5];
   out_803573697386198460[6] = delta_x[6] + nom_x[6];
   out_803573697386198460[7] = delta_x[7] + nom_x[7];
   out_803573697386198460[8] = delta_x[8] + nom_x[8];
   out_803573697386198460[9] = delta_x[9] + nom_x[9];
   out_803573697386198460[10] = delta_x[10] + nom_x[10];
   out_803573697386198460[11] = delta_x[11] + nom_x[11];
   out_803573697386198460[12] = delta_x[12] + nom_x[12];
   out_803573697386198460[13] = delta_x[13] + nom_x[13];
   out_803573697386198460[14] = delta_x[14] + nom_x[14];
   out_803573697386198460[15] = delta_x[15] + nom_x[15];
   out_803573697386198460[16] = delta_x[16] + nom_x[16];
   out_803573697386198460[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5044102928793629725) {
   out_5044102928793629725[0] = -nom_x[0] + true_x[0];
   out_5044102928793629725[1] = -nom_x[1] + true_x[1];
   out_5044102928793629725[2] = -nom_x[2] + true_x[2];
   out_5044102928793629725[3] = -nom_x[3] + true_x[3];
   out_5044102928793629725[4] = -nom_x[4] + true_x[4];
   out_5044102928793629725[5] = -nom_x[5] + true_x[5];
   out_5044102928793629725[6] = -nom_x[6] + true_x[6];
   out_5044102928793629725[7] = -nom_x[7] + true_x[7];
   out_5044102928793629725[8] = -nom_x[8] + true_x[8];
   out_5044102928793629725[9] = -nom_x[9] + true_x[9];
   out_5044102928793629725[10] = -nom_x[10] + true_x[10];
   out_5044102928793629725[11] = -nom_x[11] + true_x[11];
   out_5044102928793629725[12] = -nom_x[12] + true_x[12];
   out_5044102928793629725[13] = -nom_x[13] + true_x[13];
   out_5044102928793629725[14] = -nom_x[14] + true_x[14];
   out_5044102928793629725[15] = -nom_x[15] + true_x[15];
   out_5044102928793629725[16] = -nom_x[16] + true_x[16];
   out_5044102928793629725[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6977849423808392218) {
   out_6977849423808392218[0] = 1.0;
   out_6977849423808392218[1] = 0.0;
   out_6977849423808392218[2] = 0.0;
   out_6977849423808392218[3] = 0.0;
   out_6977849423808392218[4] = 0.0;
   out_6977849423808392218[5] = 0.0;
   out_6977849423808392218[6] = 0.0;
   out_6977849423808392218[7] = 0.0;
   out_6977849423808392218[8] = 0.0;
   out_6977849423808392218[9] = 0.0;
   out_6977849423808392218[10] = 0.0;
   out_6977849423808392218[11] = 0.0;
   out_6977849423808392218[12] = 0.0;
   out_6977849423808392218[13] = 0.0;
   out_6977849423808392218[14] = 0.0;
   out_6977849423808392218[15] = 0.0;
   out_6977849423808392218[16] = 0.0;
   out_6977849423808392218[17] = 0.0;
   out_6977849423808392218[18] = 0.0;
   out_6977849423808392218[19] = 1.0;
   out_6977849423808392218[20] = 0.0;
   out_6977849423808392218[21] = 0.0;
   out_6977849423808392218[22] = 0.0;
   out_6977849423808392218[23] = 0.0;
   out_6977849423808392218[24] = 0.0;
   out_6977849423808392218[25] = 0.0;
   out_6977849423808392218[26] = 0.0;
   out_6977849423808392218[27] = 0.0;
   out_6977849423808392218[28] = 0.0;
   out_6977849423808392218[29] = 0.0;
   out_6977849423808392218[30] = 0.0;
   out_6977849423808392218[31] = 0.0;
   out_6977849423808392218[32] = 0.0;
   out_6977849423808392218[33] = 0.0;
   out_6977849423808392218[34] = 0.0;
   out_6977849423808392218[35] = 0.0;
   out_6977849423808392218[36] = 0.0;
   out_6977849423808392218[37] = 0.0;
   out_6977849423808392218[38] = 1.0;
   out_6977849423808392218[39] = 0.0;
   out_6977849423808392218[40] = 0.0;
   out_6977849423808392218[41] = 0.0;
   out_6977849423808392218[42] = 0.0;
   out_6977849423808392218[43] = 0.0;
   out_6977849423808392218[44] = 0.0;
   out_6977849423808392218[45] = 0.0;
   out_6977849423808392218[46] = 0.0;
   out_6977849423808392218[47] = 0.0;
   out_6977849423808392218[48] = 0.0;
   out_6977849423808392218[49] = 0.0;
   out_6977849423808392218[50] = 0.0;
   out_6977849423808392218[51] = 0.0;
   out_6977849423808392218[52] = 0.0;
   out_6977849423808392218[53] = 0.0;
   out_6977849423808392218[54] = 0.0;
   out_6977849423808392218[55] = 0.0;
   out_6977849423808392218[56] = 0.0;
   out_6977849423808392218[57] = 1.0;
   out_6977849423808392218[58] = 0.0;
   out_6977849423808392218[59] = 0.0;
   out_6977849423808392218[60] = 0.0;
   out_6977849423808392218[61] = 0.0;
   out_6977849423808392218[62] = 0.0;
   out_6977849423808392218[63] = 0.0;
   out_6977849423808392218[64] = 0.0;
   out_6977849423808392218[65] = 0.0;
   out_6977849423808392218[66] = 0.0;
   out_6977849423808392218[67] = 0.0;
   out_6977849423808392218[68] = 0.0;
   out_6977849423808392218[69] = 0.0;
   out_6977849423808392218[70] = 0.0;
   out_6977849423808392218[71] = 0.0;
   out_6977849423808392218[72] = 0.0;
   out_6977849423808392218[73] = 0.0;
   out_6977849423808392218[74] = 0.0;
   out_6977849423808392218[75] = 0.0;
   out_6977849423808392218[76] = 1.0;
   out_6977849423808392218[77] = 0.0;
   out_6977849423808392218[78] = 0.0;
   out_6977849423808392218[79] = 0.0;
   out_6977849423808392218[80] = 0.0;
   out_6977849423808392218[81] = 0.0;
   out_6977849423808392218[82] = 0.0;
   out_6977849423808392218[83] = 0.0;
   out_6977849423808392218[84] = 0.0;
   out_6977849423808392218[85] = 0.0;
   out_6977849423808392218[86] = 0.0;
   out_6977849423808392218[87] = 0.0;
   out_6977849423808392218[88] = 0.0;
   out_6977849423808392218[89] = 0.0;
   out_6977849423808392218[90] = 0.0;
   out_6977849423808392218[91] = 0.0;
   out_6977849423808392218[92] = 0.0;
   out_6977849423808392218[93] = 0.0;
   out_6977849423808392218[94] = 0.0;
   out_6977849423808392218[95] = 1.0;
   out_6977849423808392218[96] = 0.0;
   out_6977849423808392218[97] = 0.0;
   out_6977849423808392218[98] = 0.0;
   out_6977849423808392218[99] = 0.0;
   out_6977849423808392218[100] = 0.0;
   out_6977849423808392218[101] = 0.0;
   out_6977849423808392218[102] = 0.0;
   out_6977849423808392218[103] = 0.0;
   out_6977849423808392218[104] = 0.0;
   out_6977849423808392218[105] = 0.0;
   out_6977849423808392218[106] = 0.0;
   out_6977849423808392218[107] = 0.0;
   out_6977849423808392218[108] = 0.0;
   out_6977849423808392218[109] = 0.0;
   out_6977849423808392218[110] = 0.0;
   out_6977849423808392218[111] = 0.0;
   out_6977849423808392218[112] = 0.0;
   out_6977849423808392218[113] = 0.0;
   out_6977849423808392218[114] = 1.0;
   out_6977849423808392218[115] = 0.0;
   out_6977849423808392218[116] = 0.0;
   out_6977849423808392218[117] = 0.0;
   out_6977849423808392218[118] = 0.0;
   out_6977849423808392218[119] = 0.0;
   out_6977849423808392218[120] = 0.0;
   out_6977849423808392218[121] = 0.0;
   out_6977849423808392218[122] = 0.0;
   out_6977849423808392218[123] = 0.0;
   out_6977849423808392218[124] = 0.0;
   out_6977849423808392218[125] = 0.0;
   out_6977849423808392218[126] = 0.0;
   out_6977849423808392218[127] = 0.0;
   out_6977849423808392218[128] = 0.0;
   out_6977849423808392218[129] = 0.0;
   out_6977849423808392218[130] = 0.0;
   out_6977849423808392218[131] = 0.0;
   out_6977849423808392218[132] = 0.0;
   out_6977849423808392218[133] = 1.0;
   out_6977849423808392218[134] = 0.0;
   out_6977849423808392218[135] = 0.0;
   out_6977849423808392218[136] = 0.0;
   out_6977849423808392218[137] = 0.0;
   out_6977849423808392218[138] = 0.0;
   out_6977849423808392218[139] = 0.0;
   out_6977849423808392218[140] = 0.0;
   out_6977849423808392218[141] = 0.0;
   out_6977849423808392218[142] = 0.0;
   out_6977849423808392218[143] = 0.0;
   out_6977849423808392218[144] = 0.0;
   out_6977849423808392218[145] = 0.0;
   out_6977849423808392218[146] = 0.0;
   out_6977849423808392218[147] = 0.0;
   out_6977849423808392218[148] = 0.0;
   out_6977849423808392218[149] = 0.0;
   out_6977849423808392218[150] = 0.0;
   out_6977849423808392218[151] = 0.0;
   out_6977849423808392218[152] = 1.0;
   out_6977849423808392218[153] = 0.0;
   out_6977849423808392218[154] = 0.0;
   out_6977849423808392218[155] = 0.0;
   out_6977849423808392218[156] = 0.0;
   out_6977849423808392218[157] = 0.0;
   out_6977849423808392218[158] = 0.0;
   out_6977849423808392218[159] = 0.0;
   out_6977849423808392218[160] = 0.0;
   out_6977849423808392218[161] = 0.0;
   out_6977849423808392218[162] = 0.0;
   out_6977849423808392218[163] = 0.0;
   out_6977849423808392218[164] = 0.0;
   out_6977849423808392218[165] = 0.0;
   out_6977849423808392218[166] = 0.0;
   out_6977849423808392218[167] = 0.0;
   out_6977849423808392218[168] = 0.0;
   out_6977849423808392218[169] = 0.0;
   out_6977849423808392218[170] = 0.0;
   out_6977849423808392218[171] = 1.0;
   out_6977849423808392218[172] = 0.0;
   out_6977849423808392218[173] = 0.0;
   out_6977849423808392218[174] = 0.0;
   out_6977849423808392218[175] = 0.0;
   out_6977849423808392218[176] = 0.0;
   out_6977849423808392218[177] = 0.0;
   out_6977849423808392218[178] = 0.0;
   out_6977849423808392218[179] = 0.0;
   out_6977849423808392218[180] = 0.0;
   out_6977849423808392218[181] = 0.0;
   out_6977849423808392218[182] = 0.0;
   out_6977849423808392218[183] = 0.0;
   out_6977849423808392218[184] = 0.0;
   out_6977849423808392218[185] = 0.0;
   out_6977849423808392218[186] = 0.0;
   out_6977849423808392218[187] = 0.0;
   out_6977849423808392218[188] = 0.0;
   out_6977849423808392218[189] = 0.0;
   out_6977849423808392218[190] = 1.0;
   out_6977849423808392218[191] = 0.0;
   out_6977849423808392218[192] = 0.0;
   out_6977849423808392218[193] = 0.0;
   out_6977849423808392218[194] = 0.0;
   out_6977849423808392218[195] = 0.0;
   out_6977849423808392218[196] = 0.0;
   out_6977849423808392218[197] = 0.0;
   out_6977849423808392218[198] = 0.0;
   out_6977849423808392218[199] = 0.0;
   out_6977849423808392218[200] = 0.0;
   out_6977849423808392218[201] = 0.0;
   out_6977849423808392218[202] = 0.0;
   out_6977849423808392218[203] = 0.0;
   out_6977849423808392218[204] = 0.0;
   out_6977849423808392218[205] = 0.0;
   out_6977849423808392218[206] = 0.0;
   out_6977849423808392218[207] = 0.0;
   out_6977849423808392218[208] = 0.0;
   out_6977849423808392218[209] = 1.0;
   out_6977849423808392218[210] = 0.0;
   out_6977849423808392218[211] = 0.0;
   out_6977849423808392218[212] = 0.0;
   out_6977849423808392218[213] = 0.0;
   out_6977849423808392218[214] = 0.0;
   out_6977849423808392218[215] = 0.0;
   out_6977849423808392218[216] = 0.0;
   out_6977849423808392218[217] = 0.0;
   out_6977849423808392218[218] = 0.0;
   out_6977849423808392218[219] = 0.0;
   out_6977849423808392218[220] = 0.0;
   out_6977849423808392218[221] = 0.0;
   out_6977849423808392218[222] = 0.0;
   out_6977849423808392218[223] = 0.0;
   out_6977849423808392218[224] = 0.0;
   out_6977849423808392218[225] = 0.0;
   out_6977849423808392218[226] = 0.0;
   out_6977849423808392218[227] = 0.0;
   out_6977849423808392218[228] = 1.0;
   out_6977849423808392218[229] = 0.0;
   out_6977849423808392218[230] = 0.0;
   out_6977849423808392218[231] = 0.0;
   out_6977849423808392218[232] = 0.0;
   out_6977849423808392218[233] = 0.0;
   out_6977849423808392218[234] = 0.0;
   out_6977849423808392218[235] = 0.0;
   out_6977849423808392218[236] = 0.0;
   out_6977849423808392218[237] = 0.0;
   out_6977849423808392218[238] = 0.0;
   out_6977849423808392218[239] = 0.0;
   out_6977849423808392218[240] = 0.0;
   out_6977849423808392218[241] = 0.0;
   out_6977849423808392218[242] = 0.0;
   out_6977849423808392218[243] = 0.0;
   out_6977849423808392218[244] = 0.0;
   out_6977849423808392218[245] = 0.0;
   out_6977849423808392218[246] = 0.0;
   out_6977849423808392218[247] = 1.0;
   out_6977849423808392218[248] = 0.0;
   out_6977849423808392218[249] = 0.0;
   out_6977849423808392218[250] = 0.0;
   out_6977849423808392218[251] = 0.0;
   out_6977849423808392218[252] = 0.0;
   out_6977849423808392218[253] = 0.0;
   out_6977849423808392218[254] = 0.0;
   out_6977849423808392218[255] = 0.0;
   out_6977849423808392218[256] = 0.0;
   out_6977849423808392218[257] = 0.0;
   out_6977849423808392218[258] = 0.0;
   out_6977849423808392218[259] = 0.0;
   out_6977849423808392218[260] = 0.0;
   out_6977849423808392218[261] = 0.0;
   out_6977849423808392218[262] = 0.0;
   out_6977849423808392218[263] = 0.0;
   out_6977849423808392218[264] = 0.0;
   out_6977849423808392218[265] = 0.0;
   out_6977849423808392218[266] = 1.0;
   out_6977849423808392218[267] = 0.0;
   out_6977849423808392218[268] = 0.0;
   out_6977849423808392218[269] = 0.0;
   out_6977849423808392218[270] = 0.0;
   out_6977849423808392218[271] = 0.0;
   out_6977849423808392218[272] = 0.0;
   out_6977849423808392218[273] = 0.0;
   out_6977849423808392218[274] = 0.0;
   out_6977849423808392218[275] = 0.0;
   out_6977849423808392218[276] = 0.0;
   out_6977849423808392218[277] = 0.0;
   out_6977849423808392218[278] = 0.0;
   out_6977849423808392218[279] = 0.0;
   out_6977849423808392218[280] = 0.0;
   out_6977849423808392218[281] = 0.0;
   out_6977849423808392218[282] = 0.0;
   out_6977849423808392218[283] = 0.0;
   out_6977849423808392218[284] = 0.0;
   out_6977849423808392218[285] = 1.0;
   out_6977849423808392218[286] = 0.0;
   out_6977849423808392218[287] = 0.0;
   out_6977849423808392218[288] = 0.0;
   out_6977849423808392218[289] = 0.0;
   out_6977849423808392218[290] = 0.0;
   out_6977849423808392218[291] = 0.0;
   out_6977849423808392218[292] = 0.0;
   out_6977849423808392218[293] = 0.0;
   out_6977849423808392218[294] = 0.0;
   out_6977849423808392218[295] = 0.0;
   out_6977849423808392218[296] = 0.0;
   out_6977849423808392218[297] = 0.0;
   out_6977849423808392218[298] = 0.0;
   out_6977849423808392218[299] = 0.0;
   out_6977849423808392218[300] = 0.0;
   out_6977849423808392218[301] = 0.0;
   out_6977849423808392218[302] = 0.0;
   out_6977849423808392218[303] = 0.0;
   out_6977849423808392218[304] = 1.0;
   out_6977849423808392218[305] = 0.0;
   out_6977849423808392218[306] = 0.0;
   out_6977849423808392218[307] = 0.0;
   out_6977849423808392218[308] = 0.0;
   out_6977849423808392218[309] = 0.0;
   out_6977849423808392218[310] = 0.0;
   out_6977849423808392218[311] = 0.0;
   out_6977849423808392218[312] = 0.0;
   out_6977849423808392218[313] = 0.0;
   out_6977849423808392218[314] = 0.0;
   out_6977849423808392218[315] = 0.0;
   out_6977849423808392218[316] = 0.0;
   out_6977849423808392218[317] = 0.0;
   out_6977849423808392218[318] = 0.0;
   out_6977849423808392218[319] = 0.0;
   out_6977849423808392218[320] = 0.0;
   out_6977849423808392218[321] = 0.0;
   out_6977849423808392218[322] = 0.0;
   out_6977849423808392218[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6941500742354929172) {
   out_6941500742354929172[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6941500742354929172[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6941500742354929172[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6941500742354929172[3] = dt*state[12] + state[3];
   out_6941500742354929172[4] = dt*state[13] + state[4];
   out_6941500742354929172[5] = dt*state[14] + state[5];
   out_6941500742354929172[6] = state[6];
   out_6941500742354929172[7] = state[7];
   out_6941500742354929172[8] = state[8];
   out_6941500742354929172[9] = state[9];
   out_6941500742354929172[10] = state[10];
   out_6941500742354929172[11] = state[11];
   out_6941500742354929172[12] = state[12];
   out_6941500742354929172[13] = state[13];
   out_6941500742354929172[14] = state[14];
   out_6941500742354929172[15] = state[15];
   out_6941500742354929172[16] = state[16];
   out_6941500742354929172[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5201761076553643544) {
   out_5201761076553643544[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5201761076553643544[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5201761076553643544[2] = 0;
   out_5201761076553643544[3] = 0;
   out_5201761076553643544[4] = 0;
   out_5201761076553643544[5] = 0;
   out_5201761076553643544[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5201761076553643544[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5201761076553643544[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5201761076553643544[9] = 0;
   out_5201761076553643544[10] = 0;
   out_5201761076553643544[11] = 0;
   out_5201761076553643544[12] = 0;
   out_5201761076553643544[13] = 0;
   out_5201761076553643544[14] = 0;
   out_5201761076553643544[15] = 0;
   out_5201761076553643544[16] = 0;
   out_5201761076553643544[17] = 0;
   out_5201761076553643544[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5201761076553643544[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5201761076553643544[20] = 0;
   out_5201761076553643544[21] = 0;
   out_5201761076553643544[22] = 0;
   out_5201761076553643544[23] = 0;
   out_5201761076553643544[24] = 0;
   out_5201761076553643544[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5201761076553643544[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5201761076553643544[27] = 0;
   out_5201761076553643544[28] = 0;
   out_5201761076553643544[29] = 0;
   out_5201761076553643544[30] = 0;
   out_5201761076553643544[31] = 0;
   out_5201761076553643544[32] = 0;
   out_5201761076553643544[33] = 0;
   out_5201761076553643544[34] = 0;
   out_5201761076553643544[35] = 0;
   out_5201761076553643544[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5201761076553643544[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5201761076553643544[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5201761076553643544[39] = 0;
   out_5201761076553643544[40] = 0;
   out_5201761076553643544[41] = 0;
   out_5201761076553643544[42] = 0;
   out_5201761076553643544[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5201761076553643544[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5201761076553643544[45] = 0;
   out_5201761076553643544[46] = 0;
   out_5201761076553643544[47] = 0;
   out_5201761076553643544[48] = 0;
   out_5201761076553643544[49] = 0;
   out_5201761076553643544[50] = 0;
   out_5201761076553643544[51] = 0;
   out_5201761076553643544[52] = 0;
   out_5201761076553643544[53] = 0;
   out_5201761076553643544[54] = 0;
   out_5201761076553643544[55] = 0;
   out_5201761076553643544[56] = 0;
   out_5201761076553643544[57] = 1;
   out_5201761076553643544[58] = 0;
   out_5201761076553643544[59] = 0;
   out_5201761076553643544[60] = 0;
   out_5201761076553643544[61] = 0;
   out_5201761076553643544[62] = 0;
   out_5201761076553643544[63] = 0;
   out_5201761076553643544[64] = 0;
   out_5201761076553643544[65] = 0;
   out_5201761076553643544[66] = dt;
   out_5201761076553643544[67] = 0;
   out_5201761076553643544[68] = 0;
   out_5201761076553643544[69] = 0;
   out_5201761076553643544[70] = 0;
   out_5201761076553643544[71] = 0;
   out_5201761076553643544[72] = 0;
   out_5201761076553643544[73] = 0;
   out_5201761076553643544[74] = 0;
   out_5201761076553643544[75] = 0;
   out_5201761076553643544[76] = 1;
   out_5201761076553643544[77] = 0;
   out_5201761076553643544[78] = 0;
   out_5201761076553643544[79] = 0;
   out_5201761076553643544[80] = 0;
   out_5201761076553643544[81] = 0;
   out_5201761076553643544[82] = 0;
   out_5201761076553643544[83] = 0;
   out_5201761076553643544[84] = 0;
   out_5201761076553643544[85] = dt;
   out_5201761076553643544[86] = 0;
   out_5201761076553643544[87] = 0;
   out_5201761076553643544[88] = 0;
   out_5201761076553643544[89] = 0;
   out_5201761076553643544[90] = 0;
   out_5201761076553643544[91] = 0;
   out_5201761076553643544[92] = 0;
   out_5201761076553643544[93] = 0;
   out_5201761076553643544[94] = 0;
   out_5201761076553643544[95] = 1;
   out_5201761076553643544[96] = 0;
   out_5201761076553643544[97] = 0;
   out_5201761076553643544[98] = 0;
   out_5201761076553643544[99] = 0;
   out_5201761076553643544[100] = 0;
   out_5201761076553643544[101] = 0;
   out_5201761076553643544[102] = 0;
   out_5201761076553643544[103] = 0;
   out_5201761076553643544[104] = dt;
   out_5201761076553643544[105] = 0;
   out_5201761076553643544[106] = 0;
   out_5201761076553643544[107] = 0;
   out_5201761076553643544[108] = 0;
   out_5201761076553643544[109] = 0;
   out_5201761076553643544[110] = 0;
   out_5201761076553643544[111] = 0;
   out_5201761076553643544[112] = 0;
   out_5201761076553643544[113] = 0;
   out_5201761076553643544[114] = 1;
   out_5201761076553643544[115] = 0;
   out_5201761076553643544[116] = 0;
   out_5201761076553643544[117] = 0;
   out_5201761076553643544[118] = 0;
   out_5201761076553643544[119] = 0;
   out_5201761076553643544[120] = 0;
   out_5201761076553643544[121] = 0;
   out_5201761076553643544[122] = 0;
   out_5201761076553643544[123] = 0;
   out_5201761076553643544[124] = 0;
   out_5201761076553643544[125] = 0;
   out_5201761076553643544[126] = 0;
   out_5201761076553643544[127] = 0;
   out_5201761076553643544[128] = 0;
   out_5201761076553643544[129] = 0;
   out_5201761076553643544[130] = 0;
   out_5201761076553643544[131] = 0;
   out_5201761076553643544[132] = 0;
   out_5201761076553643544[133] = 1;
   out_5201761076553643544[134] = 0;
   out_5201761076553643544[135] = 0;
   out_5201761076553643544[136] = 0;
   out_5201761076553643544[137] = 0;
   out_5201761076553643544[138] = 0;
   out_5201761076553643544[139] = 0;
   out_5201761076553643544[140] = 0;
   out_5201761076553643544[141] = 0;
   out_5201761076553643544[142] = 0;
   out_5201761076553643544[143] = 0;
   out_5201761076553643544[144] = 0;
   out_5201761076553643544[145] = 0;
   out_5201761076553643544[146] = 0;
   out_5201761076553643544[147] = 0;
   out_5201761076553643544[148] = 0;
   out_5201761076553643544[149] = 0;
   out_5201761076553643544[150] = 0;
   out_5201761076553643544[151] = 0;
   out_5201761076553643544[152] = 1;
   out_5201761076553643544[153] = 0;
   out_5201761076553643544[154] = 0;
   out_5201761076553643544[155] = 0;
   out_5201761076553643544[156] = 0;
   out_5201761076553643544[157] = 0;
   out_5201761076553643544[158] = 0;
   out_5201761076553643544[159] = 0;
   out_5201761076553643544[160] = 0;
   out_5201761076553643544[161] = 0;
   out_5201761076553643544[162] = 0;
   out_5201761076553643544[163] = 0;
   out_5201761076553643544[164] = 0;
   out_5201761076553643544[165] = 0;
   out_5201761076553643544[166] = 0;
   out_5201761076553643544[167] = 0;
   out_5201761076553643544[168] = 0;
   out_5201761076553643544[169] = 0;
   out_5201761076553643544[170] = 0;
   out_5201761076553643544[171] = 1;
   out_5201761076553643544[172] = 0;
   out_5201761076553643544[173] = 0;
   out_5201761076553643544[174] = 0;
   out_5201761076553643544[175] = 0;
   out_5201761076553643544[176] = 0;
   out_5201761076553643544[177] = 0;
   out_5201761076553643544[178] = 0;
   out_5201761076553643544[179] = 0;
   out_5201761076553643544[180] = 0;
   out_5201761076553643544[181] = 0;
   out_5201761076553643544[182] = 0;
   out_5201761076553643544[183] = 0;
   out_5201761076553643544[184] = 0;
   out_5201761076553643544[185] = 0;
   out_5201761076553643544[186] = 0;
   out_5201761076553643544[187] = 0;
   out_5201761076553643544[188] = 0;
   out_5201761076553643544[189] = 0;
   out_5201761076553643544[190] = 1;
   out_5201761076553643544[191] = 0;
   out_5201761076553643544[192] = 0;
   out_5201761076553643544[193] = 0;
   out_5201761076553643544[194] = 0;
   out_5201761076553643544[195] = 0;
   out_5201761076553643544[196] = 0;
   out_5201761076553643544[197] = 0;
   out_5201761076553643544[198] = 0;
   out_5201761076553643544[199] = 0;
   out_5201761076553643544[200] = 0;
   out_5201761076553643544[201] = 0;
   out_5201761076553643544[202] = 0;
   out_5201761076553643544[203] = 0;
   out_5201761076553643544[204] = 0;
   out_5201761076553643544[205] = 0;
   out_5201761076553643544[206] = 0;
   out_5201761076553643544[207] = 0;
   out_5201761076553643544[208] = 0;
   out_5201761076553643544[209] = 1;
   out_5201761076553643544[210] = 0;
   out_5201761076553643544[211] = 0;
   out_5201761076553643544[212] = 0;
   out_5201761076553643544[213] = 0;
   out_5201761076553643544[214] = 0;
   out_5201761076553643544[215] = 0;
   out_5201761076553643544[216] = 0;
   out_5201761076553643544[217] = 0;
   out_5201761076553643544[218] = 0;
   out_5201761076553643544[219] = 0;
   out_5201761076553643544[220] = 0;
   out_5201761076553643544[221] = 0;
   out_5201761076553643544[222] = 0;
   out_5201761076553643544[223] = 0;
   out_5201761076553643544[224] = 0;
   out_5201761076553643544[225] = 0;
   out_5201761076553643544[226] = 0;
   out_5201761076553643544[227] = 0;
   out_5201761076553643544[228] = 1;
   out_5201761076553643544[229] = 0;
   out_5201761076553643544[230] = 0;
   out_5201761076553643544[231] = 0;
   out_5201761076553643544[232] = 0;
   out_5201761076553643544[233] = 0;
   out_5201761076553643544[234] = 0;
   out_5201761076553643544[235] = 0;
   out_5201761076553643544[236] = 0;
   out_5201761076553643544[237] = 0;
   out_5201761076553643544[238] = 0;
   out_5201761076553643544[239] = 0;
   out_5201761076553643544[240] = 0;
   out_5201761076553643544[241] = 0;
   out_5201761076553643544[242] = 0;
   out_5201761076553643544[243] = 0;
   out_5201761076553643544[244] = 0;
   out_5201761076553643544[245] = 0;
   out_5201761076553643544[246] = 0;
   out_5201761076553643544[247] = 1;
   out_5201761076553643544[248] = 0;
   out_5201761076553643544[249] = 0;
   out_5201761076553643544[250] = 0;
   out_5201761076553643544[251] = 0;
   out_5201761076553643544[252] = 0;
   out_5201761076553643544[253] = 0;
   out_5201761076553643544[254] = 0;
   out_5201761076553643544[255] = 0;
   out_5201761076553643544[256] = 0;
   out_5201761076553643544[257] = 0;
   out_5201761076553643544[258] = 0;
   out_5201761076553643544[259] = 0;
   out_5201761076553643544[260] = 0;
   out_5201761076553643544[261] = 0;
   out_5201761076553643544[262] = 0;
   out_5201761076553643544[263] = 0;
   out_5201761076553643544[264] = 0;
   out_5201761076553643544[265] = 0;
   out_5201761076553643544[266] = 1;
   out_5201761076553643544[267] = 0;
   out_5201761076553643544[268] = 0;
   out_5201761076553643544[269] = 0;
   out_5201761076553643544[270] = 0;
   out_5201761076553643544[271] = 0;
   out_5201761076553643544[272] = 0;
   out_5201761076553643544[273] = 0;
   out_5201761076553643544[274] = 0;
   out_5201761076553643544[275] = 0;
   out_5201761076553643544[276] = 0;
   out_5201761076553643544[277] = 0;
   out_5201761076553643544[278] = 0;
   out_5201761076553643544[279] = 0;
   out_5201761076553643544[280] = 0;
   out_5201761076553643544[281] = 0;
   out_5201761076553643544[282] = 0;
   out_5201761076553643544[283] = 0;
   out_5201761076553643544[284] = 0;
   out_5201761076553643544[285] = 1;
   out_5201761076553643544[286] = 0;
   out_5201761076553643544[287] = 0;
   out_5201761076553643544[288] = 0;
   out_5201761076553643544[289] = 0;
   out_5201761076553643544[290] = 0;
   out_5201761076553643544[291] = 0;
   out_5201761076553643544[292] = 0;
   out_5201761076553643544[293] = 0;
   out_5201761076553643544[294] = 0;
   out_5201761076553643544[295] = 0;
   out_5201761076553643544[296] = 0;
   out_5201761076553643544[297] = 0;
   out_5201761076553643544[298] = 0;
   out_5201761076553643544[299] = 0;
   out_5201761076553643544[300] = 0;
   out_5201761076553643544[301] = 0;
   out_5201761076553643544[302] = 0;
   out_5201761076553643544[303] = 0;
   out_5201761076553643544[304] = 1;
   out_5201761076553643544[305] = 0;
   out_5201761076553643544[306] = 0;
   out_5201761076553643544[307] = 0;
   out_5201761076553643544[308] = 0;
   out_5201761076553643544[309] = 0;
   out_5201761076553643544[310] = 0;
   out_5201761076553643544[311] = 0;
   out_5201761076553643544[312] = 0;
   out_5201761076553643544[313] = 0;
   out_5201761076553643544[314] = 0;
   out_5201761076553643544[315] = 0;
   out_5201761076553643544[316] = 0;
   out_5201761076553643544[317] = 0;
   out_5201761076553643544[318] = 0;
   out_5201761076553643544[319] = 0;
   out_5201761076553643544[320] = 0;
   out_5201761076553643544[321] = 0;
   out_5201761076553643544[322] = 0;
   out_5201761076553643544[323] = 1;
}
void h_4(double *state, double *unused, double *out_818672620213369593) {
   out_818672620213369593[0] = state[6] + state[9];
   out_818672620213369593[1] = state[7] + state[10];
   out_818672620213369593[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3777439522706922194) {
   out_3777439522706922194[0] = 0;
   out_3777439522706922194[1] = 0;
   out_3777439522706922194[2] = 0;
   out_3777439522706922194[3] = 0;
   out_3777439522706922194[4] = 0;
   out_3777439522706922194[5] = 0;
   out_3777439522706922194[6] = 1;
   out_3777439522706922194[7] = 0;
   out_3777439522706922194[8] = 0;
   out_3777439522706922194[9] = 1;
   out_3777439522706922194[10] = 0;
   out_3777439522706922194[11] = 0;
   out_3777439522706922194[12] = 0;
   out_3777439522706922194[13] = 0;
   out_3777439522706922194[14] = 0;
   out_3777439522706922194[15] = 0;
   out_3777439522706922194[16] = 0;
   out_3777439522706922194[17] = 0;
   out_3777439522706922194[18] = 0;
   out_3777439522706922194[19] = 0;
   out_3777439522706922194[20] = 0;
   out_3777439522706922194[21] = 0;
   out_3777439522706922194[22] = 0;
   out_3777439522706922194[23] = 0;
   out_3777439522706922194[24] = 0;
   out_3777439522706922194[25] = 1;
   out_3777439522706922194[26] = 0;
   out_3777439522706922194[27] = 0;
   out_3777439522706922194[28] = 1;
   out_3777439522706922194[29] = 0;
   out_3777439522706922194[30] = 0;
   out_3777439522706922194[31] = 0;
   out_3777439522706922194[32] = 0;
   out_3777439522706922194[33] = 0;
   out_3777439522706922194[34] = 0;
   out_3777439522706922194[35] = 0;
   out_3777439522706922194[36] = 0;
   out_3777439522706922194[37] = 0;
   out_3777439522706922194[38] = 0;
   out_3777439522706922194[39] = 0;
   out_3777439522706922194[40] = 0;
   out_3777439522706922194[41] = 0;
   out_3777439522706922194[42] = 0;
   out_3777439522706922194[43] = 0;
   out_3777439522706922194[44] = 1;
   out_3777439522706922194[45] = 0;
   out_3777439522706922194[46] = 0;
   out_3777439522706922194[47] = 1;
   out_3777439522706922194[48] = 0;
   out_3777439522706922194[49] = 0;
   out_3777439522706922194[50] = 0;
   out_3777439522706922194[51] = 0;
   out_3777439522706922194[52] = 0;
   out_3777439522706922194[53] = 0;
}
void h_10(double *state, double *unused, double *out_2474201062171266197) {
   out_2474201062171266197[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_2474201062171266197[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_2474201062171266197[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_879362259745994119) {
   out_879362259745994119[0] = 0;
   out_879362259745994119[1] = 9.8100000000000005*cos(state[1]);
   out_879362259745994119[2] = 0;
   out_879362259745994119[3] = 0;
   out_879362259745994119[4] = -state[8];
   out_879362259745994119[5] = state[7];
   out_879362259745994119[6] = 0;
   out_879362259745994119[7] = state[5];
   out_879362259745994119[8] = -state[4];
   out_879362259745994119[9] = 0;
   out_879362259745994119[10] = 0;
   out_879362259745994119[11] = 0;
   out_879362259745994119[12] = 1;
   out_879362259745994119[13] = 0;
   out_879362259745994119[14] = 0;
   out_879362259745994119[15] = 1;
   out_879362259745994119[16] = 0;
   out_879362259745994119[17] = 0;
   out_879362259745994119[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_879362259745994119[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_879362259745994119[20] = 0;
   out_879362259745994119[21] = state[8];
   out_879362259745994119[22] = 0;
   out_879362259745994119[23] = -state[6];
   out_879362259745994119[24] = -state[5];
   out_879362259745994119[25] = 0;
   out_879362259745994119[26] = state[3];
   out_879362259745994119[27] = 0;
   out_879362259745994119[28] = 0;
   out_879362259745994119[29] = 0;
   out_879362259745994119[30] = 0;
   out_879362259745994119[31] = 1;
   out_879362259745994119[32] = 0;
   out_879362259745994119[33] = 0;
   out_879362259745994119[34] = 1;
   out_879362259745994119[35] = 0;
   out_879362259745994119[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_879362259745994119[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_879362259745994119[38] = 0;
   out_879362259745994119[39] = -state[7];
   out_879362259745994119[40] = state[6];
   out_879362259745994119[41] = 0;
   out_879362259745994119[42] = state[4];
   out_879362259745994119[43] = -state[3];
   out_879362259745994119[44] = 0;
   out_879362259745994119[45] = 0;
   out_879362259745994119[46] = 0;
   out_879362259745994119[47] = 0;
   out_879362259745994119[48] = 0;
   out_879362259745994119[49] = 0;
   out_879362259745994119[50] = 1;
   out_879362259745994119[51] = 0;
   out_879362259745994119[52] = 0;
   out_879362259745994119[53] = 1;
}
void h_13(double *state, double *unused, double *out_5580950042238543764) {
   out_5580950042238543764[0] = state[3];
   out_5580950042238543764[1] = state[4];
   out_5580950042238543764[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4342041442388766298) {
   out_4342041442388766298[0] = 0;
   out_4342041442388766298[1] = 0;
   out_4342041442388766298[2] = 0;
   out_4342041442388766298[3] = 1;
   out_4342041442388766298[4] = 0;
   out_4342041442388766298[5] = 0;
   out_4342041442388766298[6] = 0;
   out_4342041442388766298[7] = 0;
   out_4342041442388766298[8] = 0;
   out_4342041442388766298[9] = 0;
   out_4342041442388766298[10] = 0;
   out_4342041442388766298[11] = 0;
   out_4342041442388766298[12] = 0;
   out_4342041442388766298[13] = 0;
   out_4342041442388766298[14] = 0;
   out_4342041442388766298[15] = 0;
   out_4342041442388766298[16] = 0;
   out_4342041442388766298[17] = 0;
   out_4342041442388766298[18] = 0;
   out_4342041442388766298[19] = 0;
   out_4342041442388766298[20] = 0;
   out_4342041442388766298[21] = 0;
   out_4342041442388766298[22] = 1;
   out_4342041442388766298[23] = 0;
   out_4342041442388766298[24] = 0;
   out_4342041442388766298[25] = 0;
   out_4342041442388766298[26] = 0;
   out_4342041442388766298[27] = 0;
   out_4342041442388766298[28] = 0;
   out_4342041442388766298[29] = 0;
   out_4342041442388766298[30] = 0;
   out_4342041442388766298[31] = 0;
   out_4342041442388766298[32] = 0;
   out_4342041442388766298[33] = 0;
   out_4342041442388766298[34] = 0;
   out_4342041442388766298[35] = 0;
   out_4342041442388766298[36] = 0;
   out_4342041442388766298[37] = 0;
   out_4342041442388766298[38] = 0;
   out_4342041442388766298[39] = 0;
   out_4342041442388766298[40] = 0;
   out_4342041442388766298[41] = 1;
   out_4342041442388766298[42] = 0;
   out_4342041442388766298[43] = 0;
   out_4342041442388766298[44] = 0;
   out_4342041442388766298[45] = 0;
   out_4342041442388766298[46] = 0;
   out_4342041442388766298[47] = 0;
   out_4342041442388766298[48] = 0;
   out_4342041442388766298[49] = 0;
   out_4342041442388766298[50] = 0;
   out_4342041442388766298[51] = 0;
   out_4342041442388766298[52] = 0;
   out_4342041442388766298[53] = 0;
}
void h_14(double *state, double *unused, double *out_1597604666815629661) {
   out_1597604666815629661[0] = state[6];
   out_1597604666815629661[1] = state[7];
   out_1597604666815629661[2] = state[8];
}
void H_14(double *state, double *unused, double *out_694651090411549898) {
   out_694651090411549898[0] = 0;
   out_694651090411549898[1] = 0;
   out_694651090411549898[2] = 0;
   out_694651090411549898[3] = 0;
   out_694651090411549898[4] = 0;
   out_694651090411549898[5] = 0;
   out_694651090411549898[6] = 1;
   out_694651090411549898[7] = 0;
   out_694651090411549898[8] = 0;
   out_694651090411549898[9] = 0;
   out_694651090411549898[10] = 0;
   out_694651090411549898[11] = 0;
   out_694651090411549898[12] = 0;
   out_694651090411549898[13] = 0;
   out_694651090411549898[14] = 0;
   out_694651090411549898[15] = 0;
   out_694651090411549898[16] = 0;
   out_694651090411549898[17] = 0;
   out_694651090411549898[18] = 0;
   out_694651090411549898[19] = 0;
   out_694651090411549898[20] = 0;
   out_694651090411549898[21] = 0;
   out_694651090411549898[22] = 0;
   out_694651090411549898[23] = 0;
   out_694651090411549898[24] = 0;
   out_694651090411549898[25] = 1;
   out_694651090411549898[26] = 0;
   out_694651090411549898[27] = 0;
   out_694651090411549898[28] = 0;
   out_694651090411549898[29] = 0;
   out_694651090411549898[30] = 0;
   out_694651090411549898[31] = 0;
   out_694651090411549898[32] = 0;
   out_694651090411549898[33] = 0;
   out_694651090411549898[34] = 0;
   out_694651090411549898[35] = 0;
   out_694651090411549898[36] = 0;
   out_694651090411549898[37] = 0;
   out_694651090411549898[38] = 0;
   out_694651090411549898[39] = 0;
   out_694651090411549898[40] = 0;
   out_694651090411549898[41] = 0;
   out_694651090411549898[42] = 0;
   out_694651090411549898[43] = 0;
   out_694651090411549898[44] = 1;
   out_694651090411549898[45] = 0;
   out_694651090411549898[46] = 0;
   out_694651090411549898[47] = 0;
   out_694651090411549898[48] = 0;
   out_694651090411549898[49] = 0;
   out_694651090411549898[50] = 0;
   out_694651090411549898[51] = 0;
   out_694651090411549898[52] = 0;
   out_694651090411549898[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_803573697386198460) {
  err_fun(nom_x, delta_x, out_803573697386198460);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5044102928793629725) {
  inv_err_fun(nom_x, true_x, out_5044102928793629725);
}
void pose_H_mod_fun(double *state, double *out_6977849423808392218) {
  H_mod_fun(state, out_6977849423808392218);
}
void pose_f_fun(double *state, double dt, double *out_6941500742354929172) {
  f_fun(state,  dt, out_6941500742354929172);
}
void pose_F_fun(double *state, double dt, double *out_5201761076553643544) {
  F_fun(state,  dt, out_5201761076553643544);
}
void pose_h_4(double *state, double *unused, double *out_818672620213369593) {
  h_4(state, unused, out_818672620213369593);
}
void pose_H_4(double *state, double *unused, double *out_3777439522706922194) {
  H_4(state, unused, out_3777439522706922194);
}
void pose_h_10(double *state, double *unused, double *out_2474201062171266197) {
  h_10(state, unused, out_2474201062171266197);
}
void pose_H_10(double *state, double *unused, double *out_879362259745994119) {
  H_10(state, unused, out_879362259745994119);
}
void pose_h_13(double *state, double *unused, double *out_5580950042238543764) {
  h_13(state, unused, out_5580950042238543764);
}
void pose_H_13(double *state, double *unused, double *out_4342041442388766298) {
  H_13(state, unused, out_4342041442388766298);
}
void pose_h_14(double *state, double *unused, double *out_1597604666815629661) {
  h_14(state, unused, out_1597604666815629661);
}
void pose_H_14(double *state, double *unused, double *out_694651090411549898) {
  H_14(state, unused, out_694651090411549898);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
