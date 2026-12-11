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
void err_fun(double *nom_x, double *delta_x, double *out_7866803134480142630) {
   out_7866803134480142630[0] = delta_x[0] + nom_x[0];
   out_7866803134480142630[1] = delta_x[1] + nom_x[1];
   out_7866803134480142630[2] = delta_x[2] + nom_x[2];
   out_7866803134480142630[3] = delta_x[3] + nom_x[3];
   out_7866803134480142630[4] = delta_x[4] + nom_x[4];
   out_7866803134480142630[5] = delta_x[5] + nom_x[5];
   out_7866803134480142630[6] = delta_x[6] + nom_x[6];
   out_7866803134480142630[7] = delta_x[7] + nom_x[7];
   out_7866803134480142630[8] = delta_x[8] + nom_x[8];
   out_7866803134480142630[9] = delta_x[9] + nom_x[9];
   out_7866803134480142630[10] = delta_x[10] + nom_x[10];
   out_7866803134480142630[11] = delta_x[11] + nom_x[11];
   out_7866803134480142630[12] = delta_x[12] + nom_x[12];
   out_7866803134480142630[13] = delta_x[13] + nom_x[13];
   out_7866803134480142630[14] = delta_x[14] + nom_x[14];
   out_7866803134480142630[15] = delta_x[15] + nom_x[15];
   out_7866803134480142630[16] = delta_x[16] + nom_x[16];
   out_7866803134480142630[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5590599877404586915) {
   out_5590599877404586915[0] = -nom_x[0] + true_x[0];
   out_5590599877404586915[1] = -nom_x[1] + true_x[1];
   out_5590599877404586915[2] = -nom_x[2] + true_x[2];
   out_5590599877404586915[3] = -nom_x[3] + true_x[3];
   out_5590599877404586915[4] = -nom_x[4] + true_x[4];
   out_5590599877404586915[5] = -nom_x[5] + true_x[5];
   out_5590599877404586915[6] = -nom_x[6] + true_x[6];
   out_5590599877404586915[7] = -nom_x[7] + true_x[7];
   out_5590599877404586915[8] = -nom_x[8] + true_x[8];
   out_5590599877404586915[9] = -nom_x[9] + true_x[9];
   out_5590599877404586915[10] = -nom_x[10] + true_x[10];
   out_5590599877404586915[11] = -nom_x[11] + true_x[11];
   out_5590599877404586915[12] = -nom_x[12] + true_x[12];
   out_5590599877404586915[13] = -nom_x[13] + true_x[13];
   out_5590599877404586915[14] = -nom_x[14] + true_x[14];
   out_5590599877404586915[15] = -nom_x[15] + true_x[15];
   out_5590599877404586915[16] = -nom_x[16] + true_x[16];
   out_5590599877404586915[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8541636927052789297) {
   out_8541636927052789297[0] = 1.0;
   out_8541636927052789297[1] = 0.0;
   out_8541636927052789297[2] = 0.0;
   out_8541636927052789297[3] = 0.0;
   out_8541636927052789297[4] = 0.0;
   out_8541636927052789297[5] = 0.0;
   out_8541636927052789297[6] = 0.0;
   out_8541636927052789297[7] = 0.0;
   out_8541636927052789297[8] = 0.0;
   out_8541636927052789297[9] = 0.0;
   out_8541636927052789297[10] = 0.0;
   out_8541636927052789297[11] = 0.0;
   out_8541636927052789297[12] = 0.0;
   out_8541636927052789297[13] = 0.0;
   out_8541636927052789297[14] = 0.0;
   out_8541636927052789297[15] = 0.0;
   out_8541636927052789297[16] = 0.0;
   out_8541636927052789297[17] = 0.0;
   out_8541636927052789297[18] = 0.0;
   out_8541636927052789297[19] = 1.0;
   out_8541636927052789297[20] = 0.0;
   out_8541636927052789297[21] = 0.0;
   out_8541636927052789297[22] = 0.0;
   out_8541636927052789297[23] = 0.0;
   out_8541636927052789297[24] = 0.0;
   out_8541636927052789297[25] = 0.0;
   out_8541636927052789297[26] = 0.0;
   out_8541636927052789297[27] = 0.0;
   out_8541636927052789297[28] = 0.0;
   out_8541636927052789297[29] = 0.0;
   out_8541636927052789297[30] = 0.0;
   out_8541636927052789297[31] = 0.0;
   out_8541636927052789297[32] = 0.0;
   out_8541636927052789297[33] = 0.0;
   out_8541636927052789297[34] = 0.0;
   out_8541636927052789297[35] = 0.0;
   out_8541636927052789297[36] = 0.0;
   out_8541636927052789297[37] = 0.0;
   out_8541636927052789297[38] = 1.0;
   out_8541636927052789297[39] = 0.0;
   out_8541636927052789297[40] = 0.0;
   out_8541636927052789297[41] = 0.0;
   out_8541636927052789297[42] = 0.0;
   out_8541636927052789297[43] = 0.0;
   out_8541636927052789297[44] = 0.0;
   out_8541636927052789297[45] = 0.0;
   out_8541636927052789297[46] = 0.0;
   out_8541636927052789297[47] = 0.0;
   out_8541636927052789297[48] = 0.0;
   out_8541636927052789297[49] = 0.0;
   out_8541636927052789297[50] = 0.0;
   out_8541636927052789297[51] = 0.0;
   out_8541636927052789297[52] = 0.0;
   out_8541636927052789297[53] = 0.0;
   out_8541636927052789297[54] = 0.0;
   out_8541636927052789297[55] = 0.0;
   out_8541636927052789297[56] = 0.0;
   out_8541636927052789297[57] = 1.0;
   out_8541636927052789297[58] = 0.0;
   out_8541636927052789297[59] = 0.0;
   out_8541636927052789297[60] = 0.0;
   out_8541636927052789297[61] = 0.0;
   out_8541636927052789297[62] = 0.0;
   out_8541636927052789297[63] = 0.0;
   out_8541636927052789297[64] = 0.0;
   out_8541636927052789297[65] = 0.0;
   out_8541636927052789297[66] = 0.0;
   out_8541636927052789297[67] = 0.0;
   out_8541636927052789297[68] = 0.0;
   out_8541636927052789297[69] = 0.0;
   out_8541636927052789297[70] = 0.0;
   out_8541636927052789297[71] = 0.0;
   out_8541636927052789297[72] = 0.0;
   out_8541636927052789297[73] = 0.0;
   out_8541636927052789297[74] = 0.0;
   out_8541636927052789297[75] = 0.0;
   out_8541636927052789297[76] = 1.0;
   out_8541636927052789297[77] = 0.0;
   out_8541636927052789297[78] = 0.0;
   out_8541636927052789297[79] = 0.0;
   out_8541636927052789297[80] = 0.0;
   out_8541636927052789297[81] = 0.0;
   out_8541636927052789297[82] = 0.0;
   out_8541636927052789297[83] = 0.0;
   out_8541636927052789297[84] = 0.0;
   out_8541636927052789297[85] = 0.0;
   out_8541636927052789297[86] = 0.0;
   out_8541636927052789297[87] = 0.0;
   out_8541636927052789297[88] = 0.0;
   out_8541636927052789297[89] = 0.0;
   out_8541636927052789297[90] = 0.0;
   out_8541636927052789297[91] = 0.0;
   out_8541636927052789297[92] = 0.0;
   out_8541636927052789297[93] = 0.0;
   out_8541636927052789297[94] = 0.0;
   out_8541636927052789297[95] = 1.0;
   out_8541636927052789297[96] = 0.0;
   out_8541636927052789297[97] = 0.0;
   out_8541636927052789297[98] = 0.0;
   out_8541636927052789297[99] = 0.0;
   out_8541636927052789297[100] = 0.0;
   out_8541636927052789297[101] = 0.0;
   out_8541636927052789297[102] = 0.0;
   out_8541636927052789297[103] = 0.0;
   out_8541636927052789297[104] = 0.0;
   out_8541636927052789297[105] = 0.0;
   out_8541636927052789297[106] = 0.0;
   out_8541636927052789297[107] = 0.0;
   out_8541636927052789297[108] = 0.0;
   out_8541636927052789297[109] = 0.0;
   out_8541636927052789297[110] = 0.0;
   out_8541636927052789297[111] = 0.0;
   out_8541636927052789297[112] = 0.0;
   out_8541636927052789297[113] = 0.0;
   out_8541636927052789297[114] = 1.0;
   out_8541636927052789297[115] = 0.0;
   out_8541636927052789297[116] = 0.0;
   out_8541636927052789297[117] = 0.0;
   out_8541636927052789297[118] = 0.0;
   out_8541636927052789297[119] = 0.0;
   out_8541636927052789297[120] = 0.0;
   out_8541636927052789297[121] = 0.0;
   out_8541636927052789297[122] = 0.0;
   out_8541636927052789297[123] = 0.0;
   out_8541636927052789297[124] = 0.0;
   out_8541636927052789297[125] = 0.0;
   out_8541636927052789297[126] = 0.0;
   out_8541636927052789297[127] = 0.0;
   out_8541636927052789297[128] = 0.0;
   out_8541636927052789297[129] = 0.0;
   out_8541636927052789297[130] = 0.0;
   out_8541636927052789297[131] = 0.0;
   out_8541636927052789297[132] = 0.0;
   out_8541636927052789297[133] = 1.0;
   out_8541636927052789297[134] = 0.0;
   out_8541636927052789297[135] = 0.0;
   out_8541636927052789297[136] = 0.0;
   out_8541636927052789297[137] = 0.0;
   out_8541636927052789297[138] = 0.0;
   out_8541636927052789297[139] = 0.0;
   out_8541636927052789297[140] = 0.0;
   out_8541636927052789297[141] = 0.0;
   out_8541636927052789297[142] = 0.0;
   out_8541636927052789297[143] = 0.0;
   out_8541636927052789297[144] = 0.0;
   out_8541636927052789297[145] = 0.0;
   out_8541636927052789297[146] = 0.0;
   out_8541636927052789297[147] = 0.0;
   out_8541636927052789297[148] = 0.0;
   out_8541636927052789297[149] = 0.0;
   out_8541636927052789297[150] = 0.0;
   out_8541636927052789297[151] = 0.0;
   out_8541636927052789297[152] = 1.0;
   out_8541636927052789297[153] = 0.0;
   out_8541636927052789297[154] = 0.0;
   out_8541636927052789297[155] = 0.0;
   out_8541636927052789297[156] = 0.0;
   out_8541636927052789297[157] = 0.0;
   out_8541636927052789297[158] = 0.0;
   out_8541636927052789297[159] = 0.0;
   out_8541636927052789297[160] = 0.0;
   out_8541636927052789297[161] = 0.0;
   out_8541636927052789297[162] = 0.0;
   out_8541636927052789297[163] = 0.0;
   out_8541636927052789297[164] = 0.0;
   out_8541636927052789297[165] = 0.0;
   out_8541636927052789297[166] = 0.0;
   out_8541636927052789297[167] = 0.0;
   out_8541636927052789297[168] = 0.0;
   out_8541636927052789297[169] = 0.0;
   out_8541636927052789297[170] = 0.0;
   out_8541636927052789297[171] = 1.0;
   out_8541636927052789297[172] = 0.0;
   out_8541636927052789297[173] = 0.0;
   out_8541636927052789297[174] = 0.0;
   out_8541636927052789297[175] = 0.0;
   out_8541636927052789297[176] = 0.0;
   out_8541636927052789297[177] = 0.0;
   out_8541636927052789297[178] = 0.0;
   out_8541636927052789297[179] = 0.0;
   out_8541636927052789297[180] = 0.0;
   out_8541636927052789297[181] = 0.0;
   out_8541636927052789297[182] = 0.0;
   out_8541636927052789297[183] = 0.0;
   out_8541636927052789297[184] = 0.0;
   out_8541636927052789297[185] = 0.0;
   out_8541636927052789297[186] = 0.0;
   out_8541636927052789297[187] = 0.0;
   out_8541636927052789297[188] = 0.0;
   out_8541636927052789297[189] = 0.0;
   out_8541636927052789297[190] = 1.0;
   out_8541636927052789297[191] = 0.0;
   out_8541636927052789297[192] = 0.0;
   out_8541636927052789297[193] = 0.0;
   out_8541636927052789297[194] = 0.0;
   out_8541636927052789297[195] = 0.0;
   out_8541636927052789297[196] = 0.0;
   out_8541636927052789297[197] = 0.0;
   out_8541636927052789297[198] = 0.0;
   out_8541636927052789297[199] = 0.0;
   out_8541636927052789297[200] = 0.0;
   out_8541636927052789297[201] = 0.0;
   out_8541636927052789297[202] = 0.0;
   out_8541636927052789297[203] = 0.0;
   out_8541636927052789297[204] = 0.0;
   out_8541636927052789297[205] = 0.0;
   out_8541636927052789297[206] = 0.0;
   out_8541636927052789297[207] = 0.0;
   out_8541636927052789297[208] = 0.0;
   out_8541636927052789297[209] = 1.0;
   out_8541636927052789297[210] = 0.0;
   out_8541636927052789297[211] = 0.0;
   out_8541636927052789297[212] = 0.0;
   out_8541636927052789297[213] = 0.0;
   out_8541636927052789297[214] = 0.0;
   out_8541636927052789297[215] = 0.0;
   out_8541636927052789297[216] = 0.0;
   out_8541636927052789297[217] = 0.0;
   out_8541636927052789297[218] = 0.0;
   out_8541636927052789297[219] = 0.0;
   out_8541636927052789297[220] = 0.0;
   out_8541636927052789297[221] = 0.0;
   out_8541636927052789297[222] = 0.0;
   out_8541636927052789297[223] = 0.0;
   out_8541636927052789297[224] = 0.0;
   out_8541636927052789297[225] = 0.0;
   out_8541636927052789297[226] = 0.0;
   out_8541636927052789297[227] = 0.0;
   out_8541636927052789297[228] = 1.0;
   out_8541636927052789297[229] = 0.0;
   out_8541636927052789297[230] = 0.0;
   out_8541636927052789297[231] = 0.0;
   out_8541636927052789297[232] = 0.0;
   out_8541636927052789297[233] = 0.0;
   out_8541636927052789297[234] = 0.0;
   out_8541636927052789297[235] = 0.0;
   out_8541636927052789297[236] = 0.0;
   out_8541636927052789297[237] = 0.0;
   out_8541636927052789297[238] = 0.0;
   out_8541636927052789297[239] = 0.0;
   out_8541636927052789297[240] = 0.0;
   out_8541636927052789297[241] = 0.0;
   out_8541636927052789297[242] = 0.0;
   out_8541636927052789297[243] = 0.0;
   out_8541636927052789297[244] = 0.0;
   out_8541636927052789297[245] = 0.0;
   out_8541636927052789297[246] = 0.0;
   out_8541636927052789297[247] = 1.0;
   out_8541636927052789297[248] = 0.0;
   out_8541636927052789297[249] = 0.0;
   out_8541636927052789297[250] = 0.0;
   out_8541636927052789297[251] = 0.0;
   out_8541636927052789297[252] = 0.0;
   out_8541636927052789297[253] = 0.0;
   out_8541636927052789297[254] = 0.0;
   out_8541636927052789297[255] = 0.0;
   out_8541636927052789297[256] = 0.0;
   out_8541636927052789297[257] = 0.0;
   out_8541636927052789297[258] = 0.0;
   out_8541636927052789297[259] = 0.0;
   out_8541636927052789297[260] = 0.0;
   out_8541636927052789297[261] = 0.0;
   out_8541636927052789297[262] = 0.0;
   out_8541636927052789297[263] = 0.0;
   out_8541636927052789297[264] = 0.0;
   out_8541636927052789297[265] = 0.0;
   out_8541636927052789297[266] = 1.0;
   out_8541636927052789297[267] = 0.0;
   out_8541636927052789297[268] = 0.0;
   out_8541636927052789297[269] = 0.0;
   out_8541636927052789297[270] = 0.0;
   out_8541636927052789297[271] = 0.0;
   out_8541636927052789297[272] = 0.0;
   out_8541636927052789297[273] = 0.0;
   out_8541636927052789297[274] = 0.0;
   out_8541636927052789297[275] = 0.0;
   out_8541636927052789297[276] = 0.0;
   out_8541636927052789297[277] = 0.0;
   out_8541636927052789297[278] = 0.0;
   out_8541636927052789297[279] = 0.0;
   out_8541636927052789297[280] = 0.0;
   out_8541636927052789297[281] = 0.0;
   out_8541636927052789297[282] = 0.0;
   out_8541636927052789297[283] = 0.0;
   out_8541636927052789297[284] = 0.0;
   out_8541636927052789297[285] = 1.0;
   out_8541636927052789297[286] = 0.0;
   out_8541636927052789297[287] = 0.0;
   out_8541636927052789297[288] = 0.0;
   out_8541636927052789297[289] = 0.0;
   out_8541636927052789297[290] = 0.0;
   out_8541636927052789297[291] = 0.0;
   out_8541636927052789297[292] = 0.0;
   out_8541636927052789297[293] = 0.0;
   out_8541636927052789297[294] = 0.0;
   out_8541636927052789297[295] = 0.0;
   out_8541636927052789297[296] = 0.0;
   out_8541636927052789297[297] = 0.0;
   out_8541636927052789297[298] = 0.0;
   out_8541636927052789297[299] = 0.0;
   out_8541636927052789297[300] = 0.0;
   out_8541636927052789297[301] = 0.0;
   out_8541636927052789297[302] = 0.0;
   out_8541636927052789297[303] = 0.0;
   out_8541636927052789297[304] = 1.0;
   out_8541636927052789297[305] = 0.0;
   out_8541636927052789297[306] = 0.0;
   out_8541636927052789297[307] = 0.0;
   out_8541636927052789297[308] = 0.0;
   out_8541636927052789297[309] = 0.0;
   out_8541636927052789297[310] = 0.0;
   out_8541636927052789297[311] = 0.0;
   out_8541636927052789297[312] = 0.0;
   out_8541636927052789297[313] = 0.0;
   out_8541636927052789297[314] = 0.0;
   out_8541636927052789297[315] = 0.0;
   out_8541636927052789297[316] = 0.0;
   out_8541636927052789297[317] = 0.0;
   out_8541636927052789297[318] = 0.0;
   out_8541636927052789297[319] = 0.0;
   out_8541636927052789297[320] = 0.0;
   out_8541636927052789297[321] = 0.0;
   out_8541636927052789297[322] = 0.0;
   out_8541636927052789297[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3869089453741761531) {
   out_3869089453741761531[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3869089453741761531[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3869089453741761531[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3869089453741761531[3] = dt*state[12] + state[3];
   out_3869089453741761531[4] = dt*state[13] + state[4];
   out_3869089453741761531[5] = dt*state[14] + state[5];
   out_3869089453741761531[6] = state[6];
   out_3869089453741761531[7] = state[7];
   out_3869089453741761531[8] = state[8];
   out_3869089453741761531[9] = state[9];
   out_3869089453741761531[10] = state[10];
   out_3869089453741761531[11] = state[11];
   out_3869089453741761531[12] = state[12];
   out_3869089453741761531[13] = state[13];
   out_3869089453741761531[14] = state[14];
   out_3869089453741761531[15] = state[15];
   out_3869089453741761531[16] = state[16];
   out_3869089453741761531[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5310436909960290026) {
   out_5310436909960290026[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5310436909960290026[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5310436909960290026[2] = 0;
   out_5310436909960290026[3] = 0;
   out_5310436909960290026[4] = 0;
   out_5310436909960290026[5] = 0;
   out_5310436909960290026[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5310436909960290026[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5310436909960290026[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5310436909960290026[9] = 0;
   out_5310436909960290026[10] = 0;
   out_5310436909960290026[11] = 0;
   out_5310436909960290026[12] = 0;
   out_5310436909960290026[13] = 0;
   out_5310436909960290026[14] = 0;
   out_5310436909960290026[15] = 0;
   out_5310436909960290026[16] = 0;
   out_5310436909960290026[17] = 0;
   out_5310436909960290026[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5310436909960290026[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5310436909960290026[20] = 0;
   out_5310436909960290026[21] = 0;
   out_5310436909960290026[22] = 0;
   out_5310436909960290026[23] = 0;
   out_5310436909960290026[24] = 0;
   out_5310436909960290026[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5310436909960290026[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5310436909960290026[27] = 0;
   out_5310436909960290026[28] = 0;
   out_5310436909960290026[29] = 0;
   out_5310436909960290026[30] = 0;
   out_5310436909960290026[31] = 0;
   out_5310436909960290026[32] = 0;
   out_5310436909960290026[33] = 0;
   out_5310436909960290026[34] = 0;
   out_5310436909960290026[35] = 0;
   out_5310436909960290026[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5310436909960290026[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5310436909960290026[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5310436909960290026[39] = 0;
   out_5310436909960290026[40] = 0;
   out_5310436909960290026[41] = 0;
   out_5310436909960290026[42] = 0;
   out_5310436909960290026[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5310436909960290026[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5310436909960290026[45] = 0;
   out_5310436909960290026[46] = 0;
   out_5310436909960290026[47] = 0;
   out_5310436909960290026[48] = 0;
   out_5310436909960290026[49] = 0;
   out_5310436909960290026[50] = 0;
   out_5310436909960290026[51] = 0;
   out_5310436909960290026[52] = 0;
   out_5310436909960290026[53] = 0;
   out_5310436909960290026[54] = 0;
   out_5310436909960290026[55] = 0;
   out_5310436909960290026[56] = 0;
   out_5310436909960290026[57] = 1;
   out_5310436909960290026[58] = 0;
   out_5310436909960290026[59] = 0;
   out_5310436909960290026[60] = 0;
   out_5310436909960290026[61] = 0;
   out_5310436909960290026[62] = 0;
   out_5310436909960290026[63] = 0;
   out_5310436909960290026[64] = 0;
   out_5310436909960290026[65] = 0;
   out_5310436909960290026[66] = dt;
   out_5310436909960290026[67] = 0;
   out_5310436909960290026[68] = 0;
   out_5310436909960290026[69] = 0;
   out_5310436909960290026[70] = 0;
   out_5310436909960290026[71] = 0;
   out_5310436909960290026[72] = 0;
   out_5310436909960290026[73] = 0;
   out_5310436909960290026[74] = 0;
   out_5310436909960290026[75] = 0;
   out_5310436909960290026[76] = 1;
   out_5310436909960290026[77] = 0;
   out_5310436909960290026[78] = 0;
   out_5310436909960290026[79] = 0;
   out_5310436909960290026[80] = 0;
   out_5310436909960290026[81] = 0;
   out_5310436909960290026[82] = 0;
   out_5310436909960290026[83] = 0;
   out_5310436909960290026[84] = 0;
   out_5310436909960290026[85] = dt;
   out_5310436909960290026[86] = 0;
   out_5310436909960290026[87] = 0;
   out_5310436909960290026[88] = 0;
   out_5310436909960290026[89] = 0;
   out_5310436909960290026[90] = 0;
   out_5310436909960290026[91] = 0;
   out_5310436909960290026[92] = 0;
   out_5310436909960290026[93] = 0;
   out_5310436909960290026[94] = 0;
   out_5310436909960290026[95] = 1;
   out_5310436909960290026[96] = 0;
   out_5310436909960290026[97] = 0;
   out_5310436909960290026[98] = 0;
   out_5310436909960290026[99] = 0;
   out_5310436909960290026[100] = 0;
   out_5310436909960290026[101] = 0;
   out_5310436909960290026[102] = 0;
   out_5310436909960290026[103] = 0;
   out_5310436909960290026[104] = dt;
   out_5310436909960290026[105] = 0;
   out_5310436909960290026[106] = 0;
   out_5310436909960290026[107] = 0;
   out_5310436909960290026[108] = 0;
   out_5310436909960290026[109] = 0;
   out_5310436909960290026[110] = 0;
   out_5310436909960290026[111] = 0;
   out_5310436909960290026[112] = 0;
   out_5310436909960290026[113] = 0;
   out_5310436909960290026[114] = 1;
   out_5310436909960290026[115] = 0;
   out_5310436909960290026[116] = 0;
   out_5310436909960290026[117] = 0;
   out_5310436909960290026[118] = 0;
   out_5310436909960290026[119] = 0;
   out_5310436909960290026[120] = 0;
   out_5310436909960290026[121] = 0;
   out_5310436909960290026[122] = 0;
   out_5310436909960290026[123] = 0;
   out_5310436909960290026[124] = 0;
   out_5310436909960290026[125] = 0;
   out_5310436909960290026[126] = 0;
   out_5310436909960290026[127] = 0;
   out_5310436909960290026[128] = 0;
   out_5310436909960290026[129] = 0;
   out_5310436909960290026[130] = 0;
   out_5310436909960290026[131] = 0;
   out_5310436909960290026[132] = 0;
   out_5310436909960290026[133] = 1;
   out_5310436909960290026[134] = 0;
   out_5310436909960290026[135] = 0;
   out_5310436909960290026[136] = 0;
   out_5310436909960290026[137] = 0;
   out_5310436909960290026[138] = 0;
   out_5310436909960290026[139] = 0;
   out_5310436909960290026[140] = 0;
   out_5310436909960290026[141] = 0;
   out_5310436909960290026[142] = 0;
   out_5310436909960290026[143] = 0;
   out_5310436909960290026[144] = 0;
   out_5310436909960290026[145] = 0;
   out_5310436909960290026[146] = 0;
   out_5310436909960290026[147] = 0;
   out_5310436909960290026[148] = 0;
   out_5310436909960290026[149] = 0;
   out_5310436909960290026[150] = 0;
   out_5310436909960290026[151] = 0;
   out_5310436909960290026[152] = 1;
   out_5310436909960290026[153] = 0;
   out_5310436909960290026[154] = 0;
   out_5310436909960290026[155] = 0;
   out_5310436909960290026[156] = 0;
   out_5310436909960290026[157] = 0;
   out_5310436909960290026[158] = 0;
   out_5310436909960290026[159] = 0;
   out_5310436909960290026[160] = 0;
   out_5310436909960290026[161] = 0;
   out_5310436909960290026[162] = 0;
   out_5310436909960290026[163] = 0;
   out_5310436909960290026[164] = 0;
   out_5310436909960290026[165] = 0;
   out_5310436909960290026[166] = 0;
   out_5310436909960290026[167] = 0;
   out_5310436909960290026[168] = 0;
   out_5310436909960290026[169] = 0;
   out_5310436909960290026[170] = 0;
   out_5310436909960290026[171] = 1;
   out_5310436909960290026[172] = 0;
   out_5310436909960290026[173] = 0;
   out_5310436909960290026[174] = 0;
   out_5310436909960290026[175] = 0;
   out_5310436909960290026[176] = 0;
   out_5310436909960290026[177] = 0;
   out_5310436909960290026[178] = 0;
   out_5310436909960290026[179] = 0;
   out_5310436909960290026[180] = 0;
   out_5310436909960290026[181] = 0;
   out_5310436909960290026[182] = 0;
   out_5310436909960290026[183] = 0;
   out_5310436909960290026[184] = 0;
   out_5310436909960290026[185] = 0;
   out_5310436909960290026[186] = 0;
   out_5310436909960290026[187] = 0;
   out_5310436909960290026[188] = 0;
   out_5310436909960290026[189] = 0;
   out_5310436909960290026[190] = 1;
   out_5310436909960290026[191] = 0;
   out_5310436909960290026[192] = 0;
   out_5310436909960290026[193] = 0;
   out_5310436909960290026[194] = 0;
   out_5310436909960290026[195] = 0;
   out_5310436909960290026[196] = 0;
   out_5310436909960290026[197] = 0;
   out_5310436909960290026[198] = 0;
   out_5310436909960290026[199] = 0;
   out_5310436909960290026[200] = 0;
   out_5310436909960290026[201] = 0;
   out_5310436909960290026[202] = 0;
   out_5310436909960290026[203] = 0;
   out_5310436909960290026[204] = 0;
   out_5310436909960290026[205] = 0;
   out_5310436909960290026[206] = 0;
   out_5310436909960290026[207] = 0;
   out_5310436909960290026[208] = 0;
   out_5310436909960290026[209] = 1;
   out_5310436909960290026[210] = 0;
   out_5310436909960290026[211] = 0;
   out_5310436909960290026[212] = 0;
   out_5310436909960290026[213] = 0;
   out_5310436909960290026[214] = 0;
   out_5310436909960290026[215] = 0;
   out_5310436909960290026[216] = 0;
   out_5310436909960290026[217] = 0;
   out_5310436909960290026[218] = 0;
   out_5310436909960290026[219] = 0;
   out_5310436909960290026[220] = 0;
   out_5310436909960290026[221] = 0;
   out_5310436909960290026[222] = 0;
   out_5310436909960290026[223] = 0;
   out_5310436909960290026[224] = 0;
   out_5310436909960290026[225] = 0;
   out_5310436909960290026[226] = 0;
   out_5310436909960290026[227] = 0;
   out_5310436909960290026[228] = 1;
   out_5310436909960290026[229] = 0;
   out_5310436909960290026[230] = 0;
   out_5310436909960290026[231] = 0;
   out_5310436909960290026[232] = 0;
   out_5310436909960290026[233] = 0;
   out_5310436909960290026[234] = 0;
   out_5310436909960290026[235] = 0;
   out_5310436909960290026[236] = 0;
   out_5310436909960290026[237] = 0;
   out_5310436909960290026[238] = 0;
   out_5310436909960290026[239] = 0;
   out_5310436909960290026[240] = 0;
   out_5310436909960290026[241] = 0;
   out_5310436909960290026[242] = 0;
   out_5310436909960290026[243] = 0;
   out_5310436909960290026[244] = 0;
   out_5310436909960290026[245] = 0;
   out_5310436909960290026[246] = 0;
   out_5310436909960290026[247] = 1;
   out_5310436909960290026[248] = 0;
   out_5310436909960290026[249] = 0;
   out_5310436909960290026[250] = 0;
   out_5310436909960290026[251] = 0;
   out_5310436909960290026[252] = 0;
   out_5310436909960290026[253] = 0;
   out_5310436909960290026[254] = 0;
   out_5310436909960290026[255] = 0;
   out_5310436909960290026[256] = 0;
   out_5310436909960290026[257] = 0;
   out_5310436909960290026[258] = 0;
   out_5310436909960290026[259] = 0;
   out_5310436909960290026[260] = 0;
   out_5310436909960290026[261] = 0;
   out_5310436909960290026[262] = 0;
   out_5310436909960290026[263] = 0;
   out_5310436909960290026[264] = 0;
   out_5310436909960290026[265] = 0;
   out_5310436909960290026[266] = 1;
   out_5310436909960290026[267] = 0;
   out_5310436909960290026[268] = 0;
   out_5310436909960290026[269] = 0;
   out_5310436909960290026[270] = 0;
   out_5310436909960290026[271] = 0;
   out_5310436909960290026[272] = 0;
   out_5310436909960290026[273] = 0;
   out_5310436909960290026[274] = 0;
   out_5310436909960290026[275] = 0;
   out_5310436909960290026[276] = 0;
   out_5310436909960290026[277] = 0;
   out_5310436909960290026[278] = 0;
   out_5310436909960290026[279] = 0;
   out_5310436909960290026[280] = 0;
   out_5310436909960290026[281] = 0;
   out_5310436909960290026[282] = 0;
   out_5310436909960290026[283] = 0;
   out_5310436909960290026[284] = 0;
   out_5310436909960290026[285] = 1;
   out_5310436909960290026[286] = 0;
   out_5310436909960290026[287] = 0;
   out_5310436909960290026[288] = 0;
   out_5310436909960290026[289] = 0;
   out_5310436909960290026[290] = 0;
   out_5310436909960290026[291] = 0;
   out_5310436909960290026[292] = 0;
   out_5310436909960290026[293] = 0;
   out_5310436909960290026[294] = 0;
   out_5310436909960290026[295] = 0;
   out_5310436909960290026[296] = 0;
   out_5310436909960290026[297] = 0;
   out_5310436909960290026[298] = 0;
   out_5310436909960290026[299] = 0;
   out_5310436909960290026[300] = 0;
   out_5310436909960290026[301] = 0;
   out_5310436909960290026[302] = 0;
   out_5310436909960290026[303] = 0;
   out_5310436909960290026[304] = 1;
   out_5310436909960290026[305] = 0;
   out_5310436909960290026[306] = 0;
   out_5310436909960290026[307] = 0;
   out_5310436909960290026[308] = 0;
   out_5310436909960290026[309] = 0;
   out_5310436909960290026[310] = 0;
   out_5310436909960290026[311] = 0;
   out_5310436909960290026[312] = 0;
   out_5310436909960290026[313] = 0;
   out_5310436909960290026[314] = 0;
   out_5310436909960290026[315] = 0;
   out_5310436909960290026[316] = 0;
   out_5310436909960290026[317] = 0;
   out_5310436909960290026[318] = 0;
   out_5310436909960290026[319] = 0;
   out_5310436909960290026[320] = 0;
   out_5310436909960290026[321] = 0;
   out_5310436909960290026[322] = 0;
   out_5310436909960290026[323] = 1;
}
void h_4(double *state, double *unused, double *out_299660366317147036) {
   out_299660366317147036[0] = state[6] + state[9];
   out_299660366317147036[1] = state[7] + state[10];
   out_299660366317147036[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_6133299936812854747) {
   out_6133299936812854747[0] = 0;
   out_6133299936812854747[1] = 0;
   out_6133299936812854747[2] = 0;
   out_6133299936812854747[3] = 0;
   out_6133299936812854747[4] = 0;
   out_6133299936812854747[5] = 0;
   out_6133299936812854747[6] = 1;
   out_6133299936812854747[7] = 0;
   out_6133299936812854747[8] = 0;
   out_6133299936812854747[9] = 1;
   out_6133299936812854747[10] = 0;
   out_6133299936812854747[11] = 0;
   out_6133299936812854747[12] = 0;
   out_6133299936812854747[13] = 0;
   out_6133299936812854747[14] = 0;
   out_6133299936812854747[15] = 0;
   out_6133299936812854747[16] = 0;
   out_6133299936812854747[17] = 0;
   out_6133299936812854747[18] = 0;
   out_6133299936812854747[19] = 0;
   out_6133299936812854747[20] = 0;
   out_6133299936812854747[21] = 0;
   out_6133299936812854747[22] = 0;
   out_6133299936812854747[23] = 0;
   out_6133299936812854747[24] = 0;
   out_6133299936812854747[25] = 1;
   out_6133299936812854747[26] = 0;
   out_6133299936812854747[27] = 0;
   out_6133299936812854747[28] = 1;
   out_6133299936812854747[29] = 0;
   out_6133299936812854747[30] = 0;
   out_6133299936812854747[31] = 0;
   out_6133299936812854747[32] = 0;
   out_6133299936812854747[33] = 0;
   out_6133299936812854747[34] = 0;
   out_6133299936812854747[35] = 0;
   out_6133299936812854747[36] = 0;
   out_6133299936812854747[37] = 0;
   out_6133299936812854747[38] = 0;
   out_6133299936812854747[39] = 0;
   out_6133299936812854747[40] = 0;
   out_6133299936812854747[41] = 0;
   out_6133299936812854747[42] = 0;
   out_6133299936812854747[43] = 0;
   out_6133299936812854747[44] = 1;
   out_6133299936812854747[45] = 0;
   out_6133299936812854747[46] = 0;
   out_6133299936812854747[47] = 1;
   out_6133299936812854747[48] = 0;
   out_6133299936812854747[49] = 0;
   out_6133299936812854747[50] = 0;
   out_6133299936812854747[51] = 0;
   out_6133299936812854747[52] = 0;
   out_6133299936812854747[53] = 0;
}
void h_10(double *state, double *unused, double *out_4733964662249047013) {
   out_4733964662249047013[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4733964662249047013[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4733964662249047013[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_3810549590801266853) {
   out_3810549590801266853[0] = 0;
   out_3810549590801266853[1] = 9.8100000000000005*cos(state[1]);
   out_3810549590801266853[2] = 0;
   out_3810549590801266853[3] = 0;
   out_3810549590801266853[4] = -state[8];
   out_3810549590801266853[5] = state[7];
   out_3810549590801266853[6] = 0;
   out_3810549590801266853[7] = state[5];
   out_3810549590801266853[8] = -state[4];
   out_3810549590801266853[9] = 0;
   out_3810549590801266853[10] = 0;
   out_3810549590801266853[11] = 0;
   out_3810549590801266853[12] = 1;
   out_3810549590801266853[13] = 0;
   out_3810549590801266853[14] = 0;
   out_3810549590801266853[15] = 1;
   out_3810549590801266853[16] = 0;
   out_3810549590801266853[17] = 0;
   out_3810549590801266853[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_3810549590801266853[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_3810549590801266853[20] = 0;
   out_3810549590801266853[21] = state[8];
   out_3810549590801266853[22] = 0;
   out_3810549590801266853[23] = -state[6];
   out_3810549590801266853[24] = -state[5];
   out_3810549590801266853[25] = 0;
   out_3810549590801266853[26] = state[3];
   out_3810549590801266853[27] = 0;
   out_3810549590801266853[28] = 0;
   out_3810549590801266853[29] = 0;
   out_3810549590801266853[30] = 0;
   out_3810549590801266853[31] = 1;
   out_3810549590801266853[32] = 0;
   out_3810549590801266853[33] = 0;
   out_3810549590801266853[34] = 1;
   out_3810549590801266853[35] = 0;
   out_3810549590801266853[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_3810549590801266853[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_3810549590801266853[38] = 0;
   out_3810549590801266853[39] = -state[7];
   out_3810549590801266853[40] = state[6];
   out_3810549590801266853[41] = 0;
   out_3810549590801266853[42] = state[4];
   out_3810549590801266853[43] = -state[3];
   out_3810549590801266853[44] = 0;
   out_3810549590801266853[45] = 0;
   out_3810549590801266853[46] = 0;
   out_3810549590801266853[47] = 0;
   out_3810549590801266853[48] = 0;
   out_3810549590801266853[49] = 0;
   out_3810549590801266853[50] = 1;
   out_3810549590801266853[51] = 0;
   out_3810549590801266853[52] = 0;
   out_3810549590801266853[53] = 1;
}
void h_13(double *state, double *unused, double *out_3850817278179445038) {
   out_3850817278179445038[0] = state[3];
   out_3850817278179445038[1] = state[4];
   out_3850817278179445038[2] = state[5];
}
void H_13(double *state, double *unused, double *out_2921026111480521946) {
   out_2921026111480521946[0] = 0;
   out_2921026111480521946[1] = 0;
   out_2921026111480521946[2] = 0;
   out_2921026111480521946[3] = 1;
   out_2921026111480521946[4] = 0;
   out_2921026111480521946[5] = 0;
   out_2921026111480521946[6] = 0;
   out_2921026111480521946[7] = 0;
   out_2921026111480521946[8] = 0;
   out_2921026111480521946[9] = 0;
   out_2921026111480521946[10] = 0;
   out_2921026111480521946[11] = 0;
   out_2921026111480521946[12] = 0;
   out_2921026111480521946[13] = 0;
   out_2921026111480521946[14] = 0;
   out_2921026111480521946[15] = 0;
   out_2921026111480521946[16] = 0;
   out_2921026111480521946[17] = 0;
   out_2921026111480521946[18] = 0;
   out_2921026111480521946[19] = 0;
   out_2921026111480521946[20] = 0;
   out_2921026111480521946[21] = 0;
   out_2921026111480521946[22] = 1;
   out_2921026111480521946[23] = 0;
   out_2921026111480521946[24] = 0;
   out_2921026111480521946[25] = 0;
   out_2921026111480521946[26] = 0;
   out_2921026111480521946[27] = 0;
   out_2921026111480521946[28] = 0;
   out_2921026111480521946[29] = 0;
   out_2921026111480521946[30] = 0;
   out_2921026111480521946[31] = 0;
   out_2921026111480521946[32] = 0;
   out_2921026111480521946[33] = 0;
   out_2921026111480521946[34] = 0;
   out_2921026111480521946[35] = 0;
   out_2921026111480521946[36] = 0;
   out_2921026111480521946[37] = 0;
   out_2921026111480521946[38] = 0;
   out_2921026111480521946[39] = 0;
   out_2921026111480521946[40] = 0;
   out_2921026111480521946[41] = 1;
   out_2921026111480521946[42] = 0;
   out_2921026111480521946[43] = 0;
   out_2921026111480521946[44] = 0;
   out_2921026111480521946[45] = 0;
   out_2921026111480521946[46] = 0;
   out_2921026111480521946[47] = 0;
   out_2921026111480521946[48] = 0;
   out_2921026111480521946[49] = 0;
   out_2921026111480521946[50] = 0;
   out_2921026111480521946[51] = 0;
   out_2921026111480521946[52] = 0;
   out_2921026111480521946[53] = 0;
}
void h_14(double *state, double *unused, double *out_3692510807565806247) {
   out_3692510807565806247[0] = state[6];
   out_3692510807565806247[1] = state[7];
   out_3692510807565806247[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2170059080473370218) {
   out_2170059080473370218[0] = 0;
   out_2170059080473370218[1] = 0;
   out_2170059080473370218[2] = 0;
   out_2170059080473370218[3] = 0;
   out_2170059080473370218[4] = 0;
   out_2170059080473370218[5] = 0;
   out_2170059080473370218[6] = 1;
   out_2170059080473370218[7] = 0;
   out_2170059080473370218[8] = 0;
   out_2170059080473370218[9] = 0;
   out_2170059080473370218[10] = 0;
   out_2170059080473370218[11] = 0;
   out_2170059080473370218[12] = 0;
   out_2170059080473370218[13] = 0;
   out_2170059080473370218[14] = 0;
   out_2170059080473370218[15] = 0;
   out_2170059080473370218[16] = 0;
   out_2170059080473370218[17] = 0;
   out_2170059080473370218[18] = 0;
   out_2170059080473370218[19] = 0;
   out_2170059080473370218[20] = 0;
   out_2170059080473370218[21] = 0;
   out_2170059080473370218[22] = 0;
   out_2170059080473370218[23] = 0;
   out_2170059080473370218[24] = 0;
   out_2170059080473370218[25] = 1;
   out_2170059080473370218[26] = 0;
   out_2170059080473370218[27] = 0;
   out_2170059080473370218[28] = 0;
   out_2170059080473370218[29] = 0;
   out_2170059080473370218[30] = 0;
   out_2170059080473370218[31] = 0;
   out_2170059080473370218[32] = 0;
   out_2170059080473370218[33] = 0;
   out_2170059080473370218[34] = 0;
   out_2170059080473370218[35] = 0;
   out_2170059080473370218[36] = 0;
   out_2170059080473370218[37] = 0;
   out_2170059080473370218[38] = 0;
   out_2170059080473370218[39] = 0;
   out_2170059080473370218[40] = 0;
   out_2170059080473370218[41] = 0;
   out_2170059080473370218[42] = 0;
   out_2170059080473370218[43] = 0;
   out_2170059080473370218[44] = 1;
   out_2170059080473370218[45] = 0;
   out_2170059080473370218[46] = 0;
   out_2170059080473370218[47] = 0;
   out_2170059080473370218[48] = 0;
   out_2170059080473370218[49] = 0;
   out_2170059080473370218[50] = 0;
   out_2170059080473370218[51] = 0;
   out_2170059080473370218[52] = 0;
   out_2170059080473370218[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7866803134480142630) {
  err_fun(nom_x, delta_x, out_7866803134480142630);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5590599877404586915) {
  inv_err_fun(nom_x, true_x, out_5590599877404586915);
}
void pose_H_mod_fun(double *state, double *out_8541636927052789297) {
  H_mod_fun(state, out_8541636927052789297);
}
void pose_f_fun(double *state, double dt, double *out_3869089453741761531) {
  f_fun(state,  dt, out_3869089453741761531);
}
void pose_F_fun(double *state, double dt, double *out_5310436909960290026) {
  F_fun(state,  dt, out_5310436909960290026);
}
void pose_h_4(double *state, double *unused, double *out_299660366317147036) {
  h_4(state, unused, out_299660366317147036);
}
void pose_H_4(double *state, double *unused, double *out_6133299936812854747) {
  H_4(state, unused, out_6133299936812854747);
}
void pose_h_10(double *state, double *unused, double *out_4733964662249047013) {
  h_10(state, unused, out_4733964662249047013);
}
void pose_H_10(double *state, double *unused, double *out_3810549590801266853) {
  H_10(state, unused, out_3810549590801266853);
}
void pose_h_13(double *state, double *unused, double *out_3850817278179445038) {
  h_13(state, unused, out_3850817278179445038);
}
void pose_H_13(double *state, double *unused, double *out_2921026111480521946) {
  H_13(state, unused, out_2921026111480521946);
}
void pose_h_14(double *state, double *unused, double *out_3692510807565806247) {
  h_14(state, unused, out_3692510807565806247);
}
void pose_H_14(double *state, double *unused, double *out_2170059080473370218) {
  H_14(state, unused, out_2170059080473370218);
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
