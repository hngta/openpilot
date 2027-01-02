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
void err_fun(double *nom_x, double *delta_x, double *out_2936770190130468550) {
   out_2936770190130468550[0] = delta_x[0] + nom_x[0];
   out_2936770190130468550[1] = delta_x[1] + nom_x[1];
   out_2936770190130468550[2] = delta_x[2] + nom_x[2];
   out_2936770190130468550[3] = delta_x[3] + nom_x[3];
   out_2936770190130468550[4] = delta_x[4] + nom_x[4];
   out_2936770190130468550[5] = delta_x[5] + nom_x[5];
   out_2936770190130468550[6] = delta_x[6] + nom_x[6];
   out_2936770190130468550[7] = delta_x[7] + nom_x[7];
   out_2936770190130468550[8] = delta_x[8] + nom_x[8];
   out_2936770190130468550[9] = delta_x[9] + nom_x[9];
   out_2936770190130468550[10] = delta_x[10] + nom_x[10];
   out_2936770190130468550[11] = delta_x[11] + nom_x[11];
   out_2936770190130468550[12] = delta_x[12] + nom_x[12];
   out_2936770190130468550[13] = delta_x[13] + nom_x[13];
   out_2936770190130468550[14] = delta_x[14] + nom_x[14];
   out_2936770190130468550[15] = delta_x[15] + nom_x[15];
   out_2936770190130468550[16] = delta_x[16] + nom_x[16];
   out_2936770190130468550[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7901153740282647832) {
   out_7901153740282647832[0] = -nom_x[0] + true_x[0];
   out_7901153740282647832[1] = -nom_x[1] + true_x[1];
   out_7901153740282647832[2] = -nom_x[2] + true_x[2];
   out_7901153740282647832[3] = -nom_x[3] + true_x[3];
   out_7901153740282647832[4] = -nom_x[4] + true_x[4];
   out_7901153740282647832[5] = -nom_x[5] + true_x[5];
   out_7901153740282647832[6] = -nom_x[6] + true_x[6];
   out_7901153740282647832[7] = -nom_x[7] + true_x[7];
   out_7901153740282647832[8] = -nom_x[8] + true_x[8];
   out_7901153740282647832[9] = -nom_x[9] + true_x[9];
   out_7901153740282647832[10] = -nom_x[10] + true_x[10];
   out_7901153740282647832[11] = -nom_x[11] + true_x[11];
   out_7901153740282647832[12] = -nom_x[12] + true_x[12];
   out_7901153740282647832[13] = -nom_x[13] + true_x[13];
   out_7901153740282647832[14] = -nom_x[14] + true_x[14];
   out_7901153740282647832[15] = -nom_x[15] + true_x[15];
   out_7901153740282647832[16] = -nom_x[16] + true_x[16];
   out_7901153740282647832[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3935969751662371881) {
   out_3935969751662371881[0] = 1.0;
   out_3935969751662371881[1] = 0.0;
   out_3935969751662371881[2] = 0.0;
   out_3935969751662371881[3] = 0.0;
   out_3935969751662371881[4] = 0.0;
   out_3935969751662371881[5] = 0.0;
   out_3935969751662371881[6] = 0.0;
   out_3935969751662371881[7] = 0.0;
   out_3935969751662371881[8] = 0.0;
   out_3935969751662371881[9] = 0.0;
   out_3935969751662371881[10] = 0.0;
   out_3935969751662371881[11] = 0.0;
   out_3935969751662371881[12] = 0.0;
   out_3935969751662371881[13] = 0.0;
   out_3935969751662371881[14] = 0.0;
   out_3935969751662371881[15] = 0.0;
   out_3935969751662371881[16] = 0.0;
   out_3935969751662371881[17] = 0.0;
   out_3935969751662371881[18] = 0.0;
   out_3935969751662371881[19] = 1.0;
   out_3935969751662371881[20] = 0.0;
   out_3935969751662371881[21] = 0.0;
   out_3935969751662371881[22] = 0.0;
   out_3935969751662371881[23] = 0.0;
   out_3935969751662371881[24] = 0.0;
   out_3935969751662371881[25] = 0.0;
   out_3935969751662371881[26] = 0.0;
   out_3935969751662371881[27] = 0.0;
   out_3935969751662371881[28] = 0.0;
   out_3935969751662371881[29] = 0.0;
   out_3935969751662371881[30] = 0.0;
   out_3935969751662371881[31] = 0.0;
   out_3935969751662371881[32] = 0.0;
   out_3935969751662371881[33] = 0.0;
   out_3935969751662371881[34] = 0.0;
   out_3935969751662371881[35] = 0.0;
   out_3935969751662371881[36] = 0.0;
   out_3935969751662371881[37] = 0.0;
   out_3935969751662371881[38] = 1.0;
   out_3935969751662371881[39] = 0.0;
   out_3935969751662371881[40] = 0.0;
   out_3935969751662371881[41] = 0.0;
   out_3935969751662371881[42] = 0.0;
   out_3935969751662371881[43] = 0.0;
   out_3935969751662371881[44] = 0.0;
   out_3935969751662371881[45] = 0.0;
   out_3935969751662371881[46] = 0.0;
   out_3935969751662371881[47] = 0.0;
   out_3935969751662371881[48] = 0.0;
   out_3935969751662371881[49] = 0.0;
   out_3935969751662371881[50] = 0.0;
   out_3935969751662371881[51] = 0.0;
   out_3935969751662371881[52] = 0.0;
   out_3935969751662371881[53] = 0.0;
   out_3935969751662371881[54] = 0.0;
   out_3935969751662371881[55] = 0.0;
   out_3935969751662371881[56] = 0.0;
   out_3935969751662371881[57] = 1.0;
   out_3935969751662371881[58] = 0.0;
   out_3935969751662371881[59] = 0.0;
   out_3935969751662371881[60] = 0.0;
   out_3935969751662371881[61] = 0.0;
   out_3935969751662371881[62] = 0.0;
   out_3935969751662371881[63] = 0.0;
   out_3935969751662371881[64] = 0.0;
   out_3935969751662371881[65] = 0.0;
   out_3935969751662371881[66] = 0.0;
   out_3935969751662371881[67] = 0.0;
   out_3935969751662371881[68] = 0.0;
   out_3935969751662371881[69] = 0.0;
   out_3935969751662371881[70] = 0.0;
   out_3935969751662371881[71] = 0.0;
   out_3935969751662371881[72] = 0.0;
   out_3935969751662371881[73] = 0.0;
   out_3935969751662371881[74] = 0.0;
   out_3935969751662371881[75] = 0.0;
   out_3935969751662371881[76] = 1.0;
   out_3935969751662371881[77] = 0.0;
   out_3935969751662371881[78] = 0.0;
   out_3935969751662371881[79] = 0.0;
   out_3935969751662371881[80] = 0.0;
   out_3935969751662371881[81] = 0.0;
   out_3935969751662371881[82] = 0.0;
   out_3935969751662371881[83] = 0.0;
   out_3935969751662371881[84] = 0.0;
   out_3935969751662371881[85] = 0.0;
   out_3935969751662371881[86] = 0.0;
   out_3935969751662371881[87] = 0.0;
   out_3935969751662371881[88] = 0.0;
   out_3935969751662371881[89] = 0.0;
   out_3935969751662371881[90] = 0.0;
   out_3935969751662371881[91] = 0.0;
   out_3935969751662371881[92] = 0.0;
   out_3935969751662371881[93] = 0.0;
   out_3935969751662371881[94] = 0.0;
   out_3935969751662371881[95] = 1.0;
   out_3935969751662371881[96] = 0.0;
   out_3935969751662371881[97] = 0.0;
   out_3935969751662371881[98] = 0.0;
   out_3935969751662371881[99] = 0.0;
   out_3935969751662371881[100] = 0.0;
   out_3935969751662371881[101] = 0.0;
   out_3935969751662371881[102] = 0.0;
   out_3935969751662371881[103] = 0.0;
   out_3935969751662371881[104] = 0.0;
   out_3935969751662371881[105] = 0.0;
   out_3935969751662371881[106] = 0.0;
   out_3935969751662371881[107] = 0.0;
   out_3935969751662371881[108] = 0.0;
   out_3935969751662371881[109] = 0.0;
   out_3935969751662371881[110] = 0.0;
   out_3935969751662371881[111] = 0.0;
   out_3935969751662371881[112] = 0.0;
   out_3935969751662371881[113] = 0.0;
   out_3935969751662371881[114] = 1.0;
   out_3935969751662371881[115] = 0.0;
   out_3935969751662371881[116] = 0.0;
   out_3935969751662371881[117] = 0.0;
   out_3935969751662371881[118] = 0.0;
   out_3935969751662371881[119] = 0.0;
   out_3935969751662371881[120] = 0.0;
   out_3935969751662371881[121] = 0.0;
   out_3935969751662371881[122] = 0.0;
   out_3935969751662371881[123] = 0.0;
   out_3935969751662371881[124] = 0.0;
   out_3935969751662371881[125] = 0.0;
   out_3935969751662371881[126] = 0.0;
   out_3935969751662371881[127] = 0.0;
   out_3935969751662371881[128] = 0.0;
   out_3935969751662371881[129] = 0.0;
   out_3935969751662371881[130] = 0.0;
   out_3935969751662371881[131] = 0.0;
   out_3935969751662371881[132] = 0.0;
   out_3935969751662371881[133] = 1.0;
   out_3935969751662371881[134] = 0.0;
   out_3935969751662371881[135] = 0.0;
   out_3935969751662371881[136] = 0.0;
   out_3935969751662371881[137] = 0.0;
   out_3935969751662371881[138] = 0.0;
   out_3935969751662371881[139] = 0.0;
   out_3935969751662371881[140] = 0.0;
   out_3935969751662371881[141] = 0.0;
   out_3935969751662371881[142] = 0.0;
   out_3935969751662371881[143] = 0.0;
   out_3935969751662371881[144] = 0.0;
   out_3935969751662371881[145] = 0.0;
   out_3935969751662371881[146] = 0.0;
   out_3935969751662371881[147] = 0.0;
   out_3935969751662371881[148] = 0.0;
   out_3935969751662371881[149] = 0.0;
   out_3935969751662371881[150] = 0.0;
   out_3935969751662371881[151] = 0.0;
   out_3935969751662371881[152] = 1.0;
   out_3935969751662371881[153] = 0.0;
   out_3935969751662371881[154] = 0.0;
   out_3935969751662371881[155] = 0.0;
   out_3935969751662371881[156] = 0.0;
   out_3935969751662371881[157] = 0.0;
   out_3935969751662371881[158] = 0.0;
   out_3935969751662371881[159] = 0.0;
   out_3935969751662371881[160] = 0.0;
   out_3935969751662371881[161] = 0.0;
   out_3935969751662371881[162] = 0.0;
   out_3935969751662371881[163] = 0.0;
   out_3935969751662371881[164] = 0.0;
   out_3935969751662371881[165] = 0.0;
   out_3935969751662371881[166] = 0.0;
   out_3935969751662371881[167] = 0.0;
   out_3935969751662371881[168] = 0.0;
   out_3935969751662371881[169] = 0.0;
   out_3935969751662371881[170] = 0.0;
   out_3935969751662371881[171] = 1.0;
   out_3935969751662371881[172] = 0.0;
   out_3935969751662371881[173] = 0.0;
   out_3935969751662371881[174] = 0.0;
   out_3935969751662371881[175] = 0.0;
   out_3935969751662371881[176] = 0.0;
   out_3935969751662371881[177] = 0.0;
   out_3935969751662371881[178] = 0.0;
   out_3935969751662371881[179] = 0.0;
   out_3935969751662371881[180] = 0.0;
   out_3935969751662371881[181] = 0.0;
   out_3935969751662371881[182] = 0.0;
   out_3935969751662371881[183] = 0.0;
   out_3935969751662371881[184] = 0.0;
   out_3935969751662371881[185] = 0.0;
   out_3935969751662371881[186] = 0.0;
   out_3935969751662371881[187] = 0.0;
   out_3935969751662371881[188] = 0.0;
   out_3935969751662371881[189] = 0.0;
   out_3935969751662371881[190] = 1.0;
   out_3935969751662371881[191] = 0.0;
   out_3935969751662371881[192] = 0.0;
   out_3935969751662371881[193] = 0.0;
   out_3935969751662371881[194] = 0.0;
   out_3935969751662371881[195] = 0.0;
   out_3935969751662371881[196] = 0.0;
   out_3935969751662371881[197] = 0.0;
   out_3935969751662371881[198] = 0.0;
   out_3935969751662371881[199] = 0.0;
   out_3935969751662371881[200] = 0.0;
   out_3935969751662371881[201] = 0.0;
   out_3935969751662371881[202] = 0.0;
   out_3935969751662371881[203] = 0.0;
   out_3935969751662371881[204] = 0.0;
   out_3935969751662371881[205] = 0.0;
   out_3935969751662371881[206] = 0.0;
   out_3935969751662371881[207] = 0.0;
   out_3935969751662371881[208] = 0.0;
   out_3935969751662371881[209] = 1.0;
   out_3935969751662371881[210] = 0.0;
   out_3935969751662371881[211] = 0.0;
   out_3935969751662371881[212] = 0.0;
   out_3935969751662371881[213] = 0.0;
   out_3935969751662371881[214] = 0.0;
   out_3935969751662371881[215] = 0.0;
   out_3935969751662371881[216] = 0.0;
   out_3935969751662371881[217] = 0.0;
   out_3935969751662371881[218] = 0.0;
   out_3935969751662371881[219] = 0.0;
   out_3935969751662371881[220] = 0.0;
   out_3935969751662371881[221] = 0.0;
   out_3935969751662371881[222] = 0.0;
   out_3935969751662371881[223] = 0.0;
   out_3935969751662371881[224] = 0.0;
   out_3935969751662371881[225] = 0.0;
   out_3935969751662371881[226] = 0.0;
   out_3935969751662371881[227] = 0.0;
   out_3935969751662371881[228] = 1.0;
   out_3935969751662371881[229] = 0.0;
   out_3935969751662371881[230] = 0.0;
   out_3935969751662371881[231] = 0.0;
   out_3935969751662371881[232] = 0.0;
   out_3935969751662371881[233] = 0.0;
   out_3935969751662371881[234] = 0.0;
   out_3935969751662371881[235] = 0.0;
   out_3935969751662371881[236] = 0.0;
   out_3935969751662371881[237] = 0.0;
   out_3935969751662371881[238] = 0.0;
   out_3935969751662371881[239] = 0.0;
   out_3935969751662371881[240] = 0.0;
   out_3935969751662371881[241] = 0.0;
   out_3935969751662371881[242] = 0.0;
   out_3935969751662371881[243] = 0.0;
   out_3935969751662371881[244] = 0.0;
   out_3935969751662371881[245] = 0.0;
   out_3935969751662371881[246] = 0.0;
   out_3935969751662371881[247] = 1.0;
   out_3935969751662371881[248] = 0.0;
   out_3935969751662371881[249] = 0.0;
   out_3935969751662371881[250] = 0.0;
   out_3935969751662371881[251] = 0.0;
   out_3935969751662371881[252] = 0.0;
   out_3935969751662371881[253] = 0.0;
   out_3935969751662371881[254] = 0.0;
   out_3935969751662371881[255] = 0.0;
   out_3935969751662371881[256] = 0.0;
   out_3935969751662371881[257] = 0.0;
   out_3935969751662371881[258] = 0.0;
   out_3935969751662371881[259] = 0.0;
   out_3935969751662371881[260] = 0.0;
   out_3935969751662371881[261] = 0.0;
   out_3935969751662371881[262] = 0.0;
   out_3935969751662371881[263] = 0.0;
   out_3935969751662371881[264] = 0.0;
   out_3935969751662371881[265] = 0.0;
   out_3935969751662371881[266] = 1.0;
   out_3935969751662371881[267] = 0.0;
   out_3935969751662371881[268] = 0.0;
   out_3935969751662371881[269] = 0.0;
   out_3935969751662371881[270] = 0.0;
   out_3935969751662371881[271] = 0.0;
   out_3935969751662371881[272] = 0.0;
   out_3935969751662371881[273] = 0.0;
   out_3935969751662371881[274] = 0.0;
   out_3935969751662371881[275] = 0.0;
   out_3935969751662371881[276] = 0.0;
   out_3935969751662371881[277] = 0.0;
   out_3935969751662371881[278] = 0.0;
   out_3935969751662371881[279] = 0.0;
   out_3935969751662371881[280] = 0.0;
   out_3935969751662371881[281] = 0.0;
   out_3935969751662371881[282] = 0.0;
   out_3935969751662371881[283] = 0.0;
   out_3935969751662371881[284] = 0.0;
   out_3935969751662371881[285] = 1.0;
   out_3935969751662371881[286] = 0.0;
   out_3935969751662371881[287] = 0.0;
   out_3935969751662371881[288] = 0.0;
   out_3935969751662371881[289] = 0.0;
   out_3935969751662371881[290] = 0.0;
   out_3935969751662371881[291] = 0.0;
   out_3935969751662371881[292] = 0.0;
   out_3935969751662371881[293] = 0.0;
   out_3935969751662371881[294] = 0.0;
   out_3935969751662371881[295] = 0.0;
   out_3935969751662371881[296] = 0.0;
   out_3935969751662371881[297] = 0.0;
   out_3935969751662371881[298] = 0.0;
   out_3935969751662371881[299] = 0.0;
   out_3935969751662371881[300] = 0.0;
   out_3935969751662371881[301] = 0.0;
   out_3935969751662371881[302] = 0.0;
   out_3935969751662371881[303] = 0.0;
   out_3935969751662371881[304] = 1.0;
   out_3935969751662371881[305] = 0.0;
   out_3935969751662371881[306] = 0.0;
   out_3935969751662371881[307] = 0.0;
   out_3935969751662371881[308] = 0.0;
   out_3935969751662371881[309] = 0.0;
   out_3935969751662371881[310] = 0.0;
   out_3935969751662371881[311] = 0.0;
   out_3935969751662371881[312] = 0.0;
   out_3935969751662371881[313] = 0.0;
   out_3935969751662371881[314] = 0.0;
   out_3935969751662371881[315] = 0.0;
   out_3935969751662371881[316] = 0.0;
   out_3935969751662371881[317] = 0.0;
   out_3935969751662371881[318] = 0.0;
   out_3935969751662371881[319] = 0.0;
   out_3935969751662371881[320] = 0.0;
   out_3935969751662371881[321] = 0.0;
   out_3935969751662371881[322] = 0.0;
   out_3935969751662371881[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4092639101022960190) {
   out_4092639101022960190[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4092639101022960190[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4092639101022960190[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4092639101022960190[3] = dt*state[12] + state[3];
   out_4092639101022960190[4] = dt*state[13] + state[4];
   out_4092639101022960190[5] = dt*state[14] + state[5];
   out_4092639101022960190[6] = state[6];
   out_4092639101022960190[7] = state[7];
   out_4092639101022960190[8] = state[8];
   out_4092639101022960190[9] = state[9];
   out_4092639101022960190[10] = state[10];
   out_4092639101022960190[11] = state[11];
   out_4092639101022960190[12] = state[12];
   out_4092639101022960190[13] = state[13];
   out_4092639101022960190[14] = state[14];
   out_4092639101022960190[15] = state[15];
   out_4092639101022960190[16] = state[16];
   out_4092639101022960190[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4655864177962815115) {
   out_4655864177962815115[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4655864177962815115[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4655864177962815115[2] = 0;
   out_4655864177962815115[3] = 0;
   out_4655864177962815115[4] = 0;
   out_4655864177962815115[5] = 0;
   out_4655864177962815115[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4655864177962815115[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4655864177962815115[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4655864177962815115[9] = 0;
   out_4655864177962815115[10] = 0;
   out_4655864177962815115[11] = 0;
   out_4655864177962815115[12] = 0;
   out_4655864177962815115[13] = 0;
   out_4655864177962815115[14] = 0;
   out_4655864177962815115[15] = 0;
   out_4655864177962815115[16] = 0;
   out_4655864177962815115[17] = 0;
   out_4655864177962815115[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4655864177962815115[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4655864177962815115[20] = 0;
   out_4655864177962815115[21] = 0;
   out_4655864177962815115[22] = 0;
   out_4655864177962815115[23] = 0;
   out_4655864177962815115[24] = 0;
   out_4655864177962815115[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4655864177962815115[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4655864177962815115[27] = 0;
   out_4655864177962815115[28] = 0;
   out_4655864177962815115[29] = 0;
   out_4655864177962815115[30] = 0;
   out_4655864177962815115[31] = 0;
   out_4655864177962815115[32] = 0;
   out_4655864177962815115[33] = 0;
   out_4655864177962815115[34] = 0;
   out_4655864177962815115[35] = 0;
   out_4655864177962815115[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4655864177962815115[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4655864177962815115[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4655864177962815115[39] = 0;
   out_4655864177962815115[40] = 0;
   out_4655864177962815115[41] = 0;
   out_4655864177962815115[42] = 0;
   out_4655864177962815115[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4655864177962815115[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4655864177962815115[45] = 0;
   out_4655864177962815115[46] = 0;
   out_4655864177962815115[47] = 0;
   out_4655864177962815115[48] = 0;
   out_4655864177962815115[49] = 0;
   out_4655864177962815115[50] = 0;
   out_4655864177962815115[51] = 0;
   out_4655864177962815115[52] = 0;
   out_4655864177962815115[53] = 0;
   out_4655864177962815115[54] = 0;
   out_4655864177962815115[55] = 0;
   out_4655864177962815115[56] = 0;
   out_4655864177962815115[57] = 1;
   out_4655864177962815115[58] = 0;
   out_4655864177962815115[59] = 0;
   out_4655864177962815115[60] = 0;
   out_4655864177962815115[61] = 0;
   out_4655864177962815115[62] = 0;
   out_4655864177962815115[63] = 0;
   out_4655864177962815115[64] = 0;
   out_4655864177962815115[65] = 0;
   out_4655864177962815115[66] = dt;
   out_4655864177962815115[67] = 0;
   out_4655864177962815115[68] = 0;
   out_4655864177962815115[69] = 0;
   out_4655864177962815115[70] = 0;
   out_4655864177962815115[71] = 0;
   out_4655864177962815115[72] = 0;
   out_4655864177962815115[73] = 0;
   out_4655864177962815115[74] = 0;
   out_4655864177962815115[75] = 0;
   out_4655864177962815115[76] = 1;
   out_4655864177962815115[77] = 0;
   out_4655864177962815115[78] = 0;
   out_4655864177962815115[79] = 0;
   out_4655864177962815115[80] = 0;
   out_4655864177962815115[81] = 0;
   out_4655864177962815115[82] = 0;
   out_4655864177962815115[83] = 0;
   out_4655864177962815115[84] = 0;
   out_4655864177962815115[85] = dt;
   out_4655864177962815115[86] = 0;
   out_4655864177962815115[87] = 0;
   out_4655864177962815115[88] = 0;
   out_4655864177962815115[89] = 0;
   out_4655864177962815115[90] = 0;
   out_4655864177962815115[91] = 0;
   out_4655864177962815115[92] = 0;
   out_4655864177962815115[93] = 0;
   out_4655864177962815115[94] = 0;
   out_4655864177962815115[95] = 1;
   out_4655864177962815115[96] = 0;
   out_4655864177962815115[97] = 0;
   out_4655864177962815115[98] = 0;
   out_4655864177962815115[99] = 0;
   out_4655864177962815115[100] = 0;
   out_4655864177962815115[101] = 0;
   out_4655864177962815115[102] = 0;
   out_4655864177962815115[103] = 0;
   out_4655864177962815115[104] = dt;
   out_4655864177962815115[105] = 0;
   out_4655864177962815115[106] = 0;
   out_4655864177962815115[107] = 0;
   out_4655864177962815115[108] = 0;
   out_4655864177962815115[109] = 0;
   out_4655864177962815115[110] = 0;
   out_4655864177962815115[111] = 0;
   out_4655864177962815115[112] = 0;
   out_4655864177962815115[113] = 0;
   out_4655864177962815115[114] = 1;
   out_4655864177962815115[115] = 0;
   out_4655864177962815115[116] = 0;
   out_4655864177962815115[117] = 0;
   out_4655864177962815115[118] = 0;
   out_4655864177962815115[119] = 0;
   out_4655864177962815115[120] = 0;
   out_4655864177962815115[121] = 0;
   out_4655864177962815115[122] = 0;
   out_4655864177962815115[123] = 0;
   out_4655864177962815115[124] = 0;
   out_4655864177962815115[125] = 0;
   out_4655864177962815115[126] = 0;
   out_4655864177962815115[127] = 0;
   out_4655864177962815115[128] = 0;
   out_4655864177962815115[129] = 0;
   out_4655864177962815115[130] = 0;
   out_4655864177962815115[131] = 0;
   out_4655864177962815115[132] = 0;
   out_4655864177962815115[133] = 1;
   out_4655864177962815115[134] = 0;
   out_4655864177962815115[135] = 0;
   out_4655864177962815115[136] = 0;
   out_4655864177962815115[137] = 0;
   out_4655864177962815115[138] = 0;
   out_4655864177962815115[139] = 0;
   out_4655864177962815115[140] = 0;
   out_4655864177962815115[141] = 0;
   out_4655864177962815115[142] = 0;
   out_4655864177962815115[143] = 0;
   out_4655864177962815115[144] = 0;
   out_4655864177962815115[145] = 0;
   out_4655864177962815115[146] = 0;
   out_4655864177962815115[147] = 0;
   out_4655864177962815115[148] = 0;
   out_4655864177962815115[149] = 0;
   out_4655864177962815115[150] = 0;
   out_4655864177962815115[151] = 0;
   out_4655864177962815115[152] = 1;
   out_4655864177962815115[153] = 0;
   out_4655864177962815115[154] = 0;
   out_4655864177962815115[155] = 0;
   out_4655864177962815115[156] = 0;
   out_4655864177962815115[157] = 0;
   out_4655864177962815115[158] = 0;
   out_4655864177962815115[159] = 0;
   out_4655864177962815115[160] = 0;
   out_4655864177962815115[161] = 0;
   out_4655864177962815115[162] = 0;
   out_4655864177962815115[163] = 0;
   out_4655864177962815115[164] = 0;
   out_4655864177962815115[165] = 0;
   out_4655864177962815115[166] = 0;
   out_4655864177962815115[167] = 0;
   out_4655864177962815115[168] = 0;
   out_4655864177962815115[169] = 0;
   out_4655864177962815115[170] = 0;
   out_4655864177962815115[171] = 1;
   out_4655864177962815115[172] = 0;
   out_4655864177962815115[173] = 0;
   out_4655864177962815115[174] = 0;
   out_4655864177962815115[175] = 0;
   out_4655864177962815115[176] = 0;
   out_4655864177962815115[177] = 0;
   out_4655864177962815115[178] = 0;
   out_4655864177962815115[179] = 0;
   out_4655864177962815115[180] = 0;
   out_4655864177962815115[181] = 0;
   out_4655864177962815115[182] = 0;
   out_4655864177962815115[183] = 0;
   out_4655864177962815115[184] = 0;
   out_4655864177962815115[185] = 0;
   out_4655864177962815115[186] = 0;
   out_4655864177962815115[187] = 0;
   out_4655864177962815115[188] = 0;
   out_4655864177962815115[189] = 0;
   out_4655864177962815115[190] = 1;
   out_4655864177962815115[191] = 0;
   out_4655864177962815115[192] = 0;
   out_4655864177962815115[193] = 0;
   out_4655864177962815115[194] = 0;
   out_4655864177962815115[195] = 0;
   out_4655864177962815115[196] = 0;
   out_4655864177962815115[197] = 0;
   out_4655864177962815115[198] = 0;
   out_4655864177962815115[199] = 0;
   out_4655864177962815115[200] = 0;
   out_4655864177962815115[201] = 0;
   out_4655864177962815115[202] = 0;
   out_4655864177962815115[203] = 0;
   out_4655864177962815115[204] = 0;
   out_4655864177962815115[205] = 0;
   out_4655864177962815115[206] = 0;
   out_4655864177962815115[207] = 0;
   out_4655864177962815115[208] = 0;
   out_4655864177962815115[209] = 1;
   out_4655864177962815115[210] = 0;
   out_4655864177962815115[211] = 0;
   out_4655864177962815115[212] = 0;
   out_4655864177962815115[213] = 0;
   out_4655864177962815115[214] = 0;
   out_4655864177962815115[215] = 0;
   out_4655864177962815115[216] = 0;
   out_4655864177962815115[217] = 0;
   out_4655864177962815115[218] = 0;
   out_4655864177962815115[219] = 0;
   out_4655864177962815115[220] = 0;
   out_4655864177962815115[221] = 0;
   out_4655864177962815115[222] = 0;
   out_4655864177962815115[223] = 0;
   out_4655864177962815115[224] = 0;
   out_4655864177962815115[225] = 0;
   out_4655864177962815115[226] = 0;
   out_4655864177962815115[227] = 0;
   out_4655864177962815115[228] = 1;
   out_4655864177962815115[229] = 0;
   out_4655864177962815115[230] = 0;
   out_4655864177962815115[231] = 0;
   out_4655864177962815115[232] = 0;
   out_4655864177962815115[233] = 0;
   out_4655864177962815115[234] = 0;
   out_4655864177962815115[235] = 0;
   out_4655864177962815115[236] = 0;
   out_4655864177962815115[237] = 0;
   out_4655864177962815115[238] = 0;
   out_4655864177962815115[239] = 0;
   out_4655864177962815115[240] = 0;
   out_4655864177962815115[241] = 0;
   out_4655864177962815115[242] = 0;
   out_4655864177962815115[243] = 0;
   out_4655864177962815115[244] = 0;
   out_4655864177962815115[245] = 0;
   out_4655864177962815115[246] = 0;
   out_4655864177962815115[247] = 1;
   out_4655864177962815115[248] = 0;
   out_4655864177962815115[249] = 0;
   out_4655864177962815115[250] = 0;
   out_4655864177962815115[251] = 0;
   out_4655864177962815115[252] = 0;
   out_4655864177962815115[253] = 0;
   out_4655864177962815115[254] = 0;
   out_4655864177962815115[255] = 0;
   out_4655864177962815115[256] = 0;
   out_4655864177962815115[257] = 0;
   out_4655864177962815115[258] = 0;
   out_4655864177962815115[259] = 0;
   out_4655864177962815115[260] = 0;
   out_4655864177962815115[261] = 0;
   out_4655864177962815115[262] = 0;
   out_4655864177962815115[263] = 0;
   out_4655864177962815115[264] = 0;
   out_4655864177962815115[265] = 0;
   out_4655864177962815115[266] = 1;
   out_4655864177962815115[267] = 0;
   out_4655864177962815115[268] = 0;
   out_4655864177962815115[269] = 0;
   out_4655864177962815115[270] = 0;
   out_4655864177962815115[271] = 0;
   out_4655864177962815115[272] = 0;
   out_4655864177962815115[273] = 0;
   out_4655864177962815115[274] = 0;
   out_4655864177962815115[275] = 0;
   out_4655864177962815115[276] = 0;
   out_4655864177962815115[277] = 0;
   out_4655864177962815115[278] = 0;
   out_4655864177962815115[279] = 0;
   out_4655864177962815115[280] = 0;
   out_4655864177962815115[281] = 0;
   out_4655864177962815115[282] = 0;
   out_4655864177962815115[283] = 0;
   out_4655864177962815115[284] = 0;
   out_4655864177962815115[285] = 1;
   out_4655864177962815115[286] = 0;
   out_4655864177962815115[287] = 0;
   out_4655864177962815115[288] = 0;
   out_4655864177962815115[289] = 0;
   out_4655864177962815115[290] = 0;
   out_4655864177962815115[291] = 0;
   out_4655864177962815115[292] = 0;
   out_4655864177962815115[293] = 0;
   out_4655864177962815115[294] = 0;
   out_4655864177962815115[295] = 0;
   out_4655864177962815115[296] = 0;
   out_4655864177962815115[297] = 0;
   out_4655864177962815115[298] = 0;
   out_4655864177962815115[299] = 0;
   out_4655864177962815115[300] = 0;
   out_4655864177962815115[301] = 0;
   out_4655864177962815115[302] = 0;
   out_4655864177962815115[303] = 0;
   out_4655864177962815115[304] = 1;
   out_4655864177962815115[305] = 0;
   out_4655864177962815115[306] = 0;
   out_4655864177962815115[307] = 0;
   out_4655864177962815115[308] = 0;
   out_4655864177962815115[309] = 0;
   out_4655864177962815115[310] = 0;
   out_4655864177962815115[311] = 0;
   out_4655864177962815115[312] = 0;
   out_4655864177962815115[313] = 0;
   out_4655864177962815115[314] = 0;
   out_4655864177962815115[315] = 0;
   out_4655864177962815115[316] = 0;
   out_4655864177962815115[317] = 0;
   out_4655864177962815115[318] = 0;
   out_4655864177962815115[319] = 0;
   out_4655864177962815115[320] = 0;
   out_4655864177962815115[321] = 0;
   out_4655864177962815115[322] = 0;
   out_4655864177962815115[323] = 1;
}
void h_4(double *state, double *unused, double *out_8101120830148080766) {
   out_8101120830148080766[0] = state[6] + state[9];
   out_8101120830148080766[1] = state[7] + state[10];
   out_8101120830148080766[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_164162541818464309) {
   out_164162541818464309[0] = 0;
   out_164162541818464309[1] = 0;
   out_164162541818464309[2] = 0;
   out_164162541818464309[3] = 0;
   out_164162541818464309[4] = 0;
   out_164162541818464309[5] = 0;
   out_164162541818464309[6] = 1;
   out_164162541818464309[7] = 0;
   out_164162541818464309[8] = 0;
   out_164162541818464309[9] = 1;
   out_164162541818464309[10] = 0;
   out_164162541818464309[11] = 0;
   out_164162541818464309[12] = 0;
   out_164162541818464309[13] = 0;
   out_164162541818464309[14] = 0;
   out_164162541818464309[15] = 0;
   out_164162541818464309[16] = 0;
   out_164162541818464309[17] = 0;
   out_164162541818464309[18] = 0;
   out_164162541818464309[19] = 0;
   out_164162541818464309[20] = 0;
   out_164162541818464309[21] = 0;
   out_164162541818464309[22] = 0;
   out_164162541818464309[23] = 0;
   out_164162541818464309[24] = 0;
   out_164162541818464309[25] = 1;
   out_164162541818464309[26] = 0;
   out_164162541818464309[27] = 0;
   out_164162541818464309[28] = 1;
   out_164162541818464309[29] = 0;
   out_164162541818464309[30] = 0;
   out_164162541818464309[31] = 0;
   out_164162541818464309[32] = 0;
   out_164162541818464309[33] = 0;
   out_164162541818464309[34] = 0;
   out_164162541818464309[35] = 0;
   out_164162541818464309[36] = 0;
   out_164162541818464309[37] = 0;
   out_164162541818464309[38] = 0;
   out_164162541818464309[39] = 0;
   out_164162541818464309[40] = 0;
   out_164162541818464309[41] = 0;
   out_164162541818464309[42] = 0;
   out_164162541818464309[43] = 0;
   out_164162541818464309[44] = 1;
   out_164162541818464309[45] = 0;
   out_164162541818464309[46] = 0;
   out_164162541818464309[47] = 1;
   out_164162541818464309[48] = 0;
   out_164162541818464309[49] = 0;
   out_164162541818464309[50] = 0;
   out_164162541818464309[51] = 0;
   out_164162541818464309[52] = 0;
   out_164162541818464309[53] = 0;
}
void h_10(double *state, double *unused, double *out_1903715808138727206) {
   out_1903715808138727206[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1903715808138727206[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1903715808138727206[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6741867210999663133) {
   out_6741867210999663133[0] = 0;
   out_6741867210999663133[1] = 9.8100000000000005*cos(state[1]);
   out_6741867210999663133[2] = 0;
   out_6741867210999663133[3] = 0;
   out_6741867210999663133[4] = -state[8];
   out_6741867210999663133[5] = state[7];
   out_6741867210999663133[6] = 0;
   out_6741867210999663133[7] = state[5];
   out_6741867210999663133[8] = -state[4];
   out_6741867210999663133[9] = 0;
   out_6741867210999663133[10] = 0;
   out_6741867210999663133[11] = 0;
   out_6741867210999663133[12] = 1;
   out_6741867210999663133[13] = 0;
   out_6741867210999663133[14] = 0;
   out_6741867210999663133[15] = 1;
   out_6741867210999663133[16] = 0;
   out_6741867210999663133[17] = 0;
   out_6741867210999663133[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6741867210999663133[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6741867210999663133[20] = 0;
   out_6741867210999663133[21] = state[8];
   out_6741867210999663133[22] = 0;
   out_6741867210999663133[23] = -state[6];
   out_6741867210999663133[24] = -state[5];
   out_6741867210999663133[25] = 0;
   out_6741867210999663133[26] = state[3];
   out_6741867210999663133[27] = 0;
   out_6741867210999663133[28] = 0;
   out_6741867210999663133[29] = 0;
   out_6741867210999663133[30] = 0;
   out_6741867210999663133[31] = 1;
   out_6741867210999663133[32] = 0;
   out_6741867210999663133[33] = 0;
   out_6741867210999663133[34] = 1;
   out_6741867210999663133[35] = 0;
   out_6741867210999663133[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6741867210999663133[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6741867210999663133[38] = 0;
   out_6741867210999663133[39] = -state[7];
   out_6741867210999663133[40] = state[6];
   out_6741867210999663133[41] = 0;
   out_6741867210999663133[42] = state[4];
   out_6741867210999663133[43] = -state[3];
   out_6741867210999663133[44] = 0;
   out_6741867210999663133[45] = 0;
   out_6741867210999663133[46] = 0;
   out_6741867210999663133[47] = 0;
   out_6741867210999663133[48] = 0;
   out_6741867210999663133[49] = 0;
   out_6741867210999663133[50] = 1;
   out_6741867210999663133[51] = 0;
   out_6741867210999663133[52] = 0;
   out_6741867210999663133[53] = 1;
}
void h_13(double *state, double *unused, double *out_2890386872597815864) {
   out_2890386872597815864[0] = state[3];
   out_2890386872597815864[1] = state[4];
   out_2890386872597815864[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7446468666498236620) {
   out_7446468666498236620[0] = 0;
   out_7446468666498236620[1] = 0;
   out_7446468666498236620[2] = 0;
   out_7446468666498236620[3] = 1;
   out_7446468666498236620[4] = 0;
   out_7446468666498236620[5] = 0;
   out_7446468666498236620[6] = 0;
   out_7446468666498236620[7] = 0;
   out_7446468666498236620[8] = 0;
   out_7446468666498236620[9] = 0;
   out_7446468666498236620[10] = 0;
   out_7446468666498236620[11] = 0;
   out_7446468666498236620[12] = 0;
   out_7446468666498236620[13] = 0;
   out_7446468666498236620[14] = 0;
   out_7446468666498236620[15] = 0;
   out_7446468666498236620[16] = 0;
   out_7446468666498236620[17] = 0;
   out_7446468666498236620[18] = 0;
   out_7446468666498236620[19] = 0;
   out_7446468666498236620[20] = 0;
   out_7446468666498236620[21] = 0;
   out_7446468666498236620[22] = 1;
   out_7446468666498236620[23] = 0;
   out_7446468666498236620[24] = 0;
   out_7446468666498236620[25] = 0;
   out_7446468666498236620[26] = 0;
   out_7446468666498236620[27] = 0;
   out_7446468666498236620[28] = 0;
   out_7446468666498236620[29] = 0;
   out_7446468666498236620[30] = 0;
   out_7446468666498236620[31] = 0;
   out_7446468666498236620[32] = 0;
   out_7446468666498236620[33] = 0;
   out_7446468666498236620[34] = 0;
   out_7446468666498236620[35] = 0;
   out_7446468666498236620[36] = 0;
   out_7446468666498236620[37] = 0;
   out_7446468666498236620[38] = 0;
   out_7446468666498236620[39] = 0;
   out_7446468666498236620[40] = 0;
   out_7446468666498236620[41] = 1;
   out_7446468666498236620[42] = 0;
   out_7446468666498236620[43] = 0;
   out_7446468666498236620[44] = 0;
   out_7446468666498236620[45] = 0;
   out_7446468666498236620[46] = 0;
   out_7446468666498236620[47] = 0;
   out_7446468666498236620[48] = 0;
   out_7446468666498236620[49] = 0;
   out_7446468666498236620[50] = 0;
   out_7446468666498236620[51] = 0;
   out_7446468666498236620[52] = 0;
   out_7446468666498236620[53] = 0;
}
void h_14(double *state, double *unused, double *out_1526986779331240969) {
   out_1526986779331240969[0] = state[6];
   out_1526986779331240969[1] = state[7];
   out_1526986779331240969[2] = state[8];
}
void H_14(double *state, double *unused, double *out_3799078314521020220) {
   out_3799078314521020220[0] = 0;
   out_3799078314521020220[1] = 0;
   out_3799078314521020220[2] = 0;
   out_3799078314521020220[3] = 0;
   out_3799078314521020220[4] = 0;
   out_3799078314521020220[5] = 0;
   out_3799078314521020220[6] = 1;
   out_3799078314521020220[7] = 0;
   out_3799078314521020220[8] = 0;
   out_3799078314521020220[9] = 0;
   out_3799078314521020220[10] = 0;
   out_3799078314521020220[11] = 0;
   out_3799078314521020220[12] = 0;
   out_3799078314521020220[13] = 0;
   out_3799078314521020220[14] = 0;
   out_3799078314521020220[15] = 0;
   out_3799078314521020220[16] = 0;
   out_3799078314521020220[17] = 0;
   out_3799078314521020220[18] = 0;
   out_3799078314521020220[19] = 0;
   out_3799078314521020220[20] = 0;
   out_3799078314521020220[21] = 0;
   out_3799078314521020220[22] = 0;
   out_3799078314521020220[23] = 0;
   out_3799078314521020220[24] = 0;
   out_3799078314521020220[25] = 1;
   out_3799078314521020220[26] = 0;
   out_3799078314521020220[27] = 0;
   out_3799078314521020220[28] = 0;
   out_3799078314521020220[29] = 0;
   out_3799078314521020220[30] = 0;
   out_3799078314521020220[31] = 0;
   out_3799078314521020220[32] = 0;
   out_3799078314521020220[33] = 0;
   out_3799078314521020220[34] = 0;
   out_3799078314521020220[35] = 0;
   out_3799078314521020220[36] = 0;
   out_3799078314521020220[37] = 0;
   out_3799078314521020220[38] = 0;
   out_3799078314521020220[39] = 0;
   out_3799078314521020220[40] = 0;
   out_3799078314521020220[41] = 0;
   out_3799078314521020220[42] = 0;
   out_3799078314521020220[43] = 0;
   out_3799078314521020220[44] = 1;
   out_3799078314521020220[45] = 0;
   out_3799078314521020220[46] = 0;
   out_3799078314521020220[47] = 0;
   out_3799078314521020220[48] = 0;
   out_3799078314521020220[49] = 0;
   out_3799078314521020220[50] = 0;
   out_3799078314521020220[51] = 0;
   out_3799078314521020220[52] = 0;
   out_3799078314521020220[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_2936770190130468550) {
  err_fun(nom_x, delta_x, out_2936770190130468550);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7901153740282647832) {
  inv_err_fun(nom_x, true_x, out_7901153740282647832);
}
void pose_H_mod_fun(double *state, double *out_3935969751662371881) {
  H_mod_fun(state, out_3935969751662371881);
}
void pose_f_fun(double *state, double dt, double *out_4092639101022960190) {
  f_fun(state,  dt, out_4092639101022960190);
}
void pose_F_fun(double *state, double dt, double *out_4655864177962815115) {
  F_fun(state,  dt, out_4655864177962815115);
}
void pose_h_4(double *state, double *unused, double *out_8101120830148080766) {
  h_4(state, unused, out_8101120830148080766);
}
void pose_H_4(double *state, double *unused, double *out_164162541818464309) {
  H_4(state, unused, out_164162541818464309);
}
void pose_h_10(double *state, double *unused, double *out_1903715808138727206) {
  h_10(state, unused, out_1903715808138727206);
}
void pose_H_10(double *state, double *unused, double *out_6741867210999663133) {
  H_10(state, unused, out_6741867210999663133);
}
void pose_h_13(double *state, double *unused, double *out_2890386872597815864) {
  h_13(state, unused, out_2890386872597815864);
}
void pose_H_13(double *state, double *unused, double *out_7446468666498236620) {
  H_13(state, unused, out_7446468666498236620);
}
void pose_h_14(double *state, double *unused, double *out_1526986779331240969) {
  h_14(state, unused, out_1526986779331240969);
}
void pose_H_14(double *state, double *unused, double *out_3799078314521020220) {
  H_14(state, unused, out_3799078314521020220);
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
