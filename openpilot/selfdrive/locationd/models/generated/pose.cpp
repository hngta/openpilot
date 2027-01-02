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
void err_fun(double *nom_x, double *delta_x, double *out_6060222494026744271) {
   out_6060222494026744271[0] = delta_x[0] + nom_x[0];
   out_6060222494026744271[1] = delta_x[1] + nom_x[1];
   out_6060222494026744271[2] = delta_x[2] + nom_x[2];
   out_6060222494026744271[3] = delta_x[3] + nom_x[3];
   out_6060222494026744271[4] = delta_x[4] + nom_x[4];
   out_6060222494026744271[5] = delta_x[5] + nom_x[5];
   out_6060222494026744271[6] = delta_x[6] + nom_x[6];
   out_6060222494026744271[7] = delta_x[7] + nom_x[7];
   out_6060222494026744271[8] = delta_x[8] + nom_x[8];
   out_6060222494026744271[9] = delta_x[9] + nom_x[9];
   out_6060222494026744271[10] = delta_x[10] + nom_x[10];
   out_6060222494026744271[11] = delta_x[11] + nom_x[11];
   out_6060222494026744271[12] = delta_x[12] + nom_x[12];
   out_6060222494026744271[13] = delta_x[13] + nom_x[13];
   out_6060222494026744271[14] = delta_x[14] + nom_x[14];
   out_6060222494026744271[15] = delta_x[15] + nom_x[15];
   out_6060222494026744271[16] = delta_x[16] + nom_x[16];
   out_6060222494026744271[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5478241122510880224) {
   out_5478241122510880224[0] = -nom_x[0] + true_x[0];
   out_5478241122510880224[1] = -nom_x[1] + true_x[1];
   out_5478241122510880224[2] = -nom_x[2] + true_x[2];
   out_5478241122510880224[3] = -nom_x[3] + true_x[3];
   out_5478241122510880224[4] = -nom_x[4] + true_x[4];
   out_5478241122510880224[5] = -nom_x[5] + true_x[5];
   out_5478241122510880224[6] = -nom_x[6] + true_x[6];
   out_5478241122510880224[7] = -nom_x[7] + true_x[7];
   out_5478241122510880224[8] = -nom_x[8] + true_x[8];
   out_5478241122510880224[9] = -nom_x[9] + true_x[9];
   out_5478241122510880224[10] = -nom_x[10] + true_x[10];
   out_5478241122510880224[11] = -nom_x[11] + true_x[11];
   out_5478241122510880224[12] = -nom_x[12] + true_x[12];
   out_5478241122510880224[13] = -nom_x[13] + true_x[13];
   out_5478241122510880224[14] = -nom_x[14] + true_x[14];
   out_5478241122510880224[15] = -nom_x[15] + true_x[15];
   out_5478241122510880224[16] = -nom_x[16] + true_x[16];
   out_5478241122510880224[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6815133486425880698) {
   out_6815133486425880698[0] = 1.0;
   out_6815133486425880698[1] = 0.0;
   out_6815133486425880698[2] = 0.0;
   out_6815133486425880698[3] = 0.0;
   out_6815133486425880698[4] = 0.0;
   out_6815133486425880698[5] = 0.0;
   out_6815133486425880698[6] = 0.0;
   out_6815133486425880698[7] = 0.0;
   out_6815133486425880698[8] = 0.0;
   out_6815133486425880698[9] = 0.0;
   out_6815133486425880698[10] = 0.0;
   out_6815133486425880698[11] = 0.0;
   out_6815133486425880698[12] = 0.0;
   out_6815133486425880698[13] = 0.0;
   out_6815133486425880698[14] = 0.0;
   out_6815133486425880698[15] = 0.0;
   out_6815133486425880698[16] = 0.0;
   out_6815133486425880698[17] = 0.0;
   out_6815133486425880698[18] = 0.0;
   out_6815133486425880698[19] = 1.0;
   out_6815133486425880698[20] = 0.0;
   out_6815133486425880698[21] = 0.0;
   out_6815133486425880698[22] = 0.0;
   out_6815133486425880698[23] = 0.0;
   out_6815133486425880698[24] = 0.0;
   out_6815133486425880698[25] = 0.0;
   out_6815133486425880698[26] = 0.0;
   out_6815133486425880698[27] = 0.0;
   out_6815133486425880698[28] = 0.0;
   out_6815133486425880698[29] = 0.0;
   out_6815133486425880698[30] = 0.0;
   out_6815133486425880698[31] = 0.0;
   out_6815133486425880698[32] = 0.0;
   out_6815133486425880698[33] = 0.0;
   out_6815133486425880698[34] = 0.0;
   out_6815133486425880698[35] = 0.0;
   out_6815133486425880698[36] = 0.0;
   out_6815133486425880698[37] = 0.0;
   out_6815133486425880698[38] = 1.0;
   out_6815133486425880698[39] = 0.0;
   out_6815133486425880698[40] = 0.0;
   out_6815133486425880698[41] = 0.0;
   out_6815133486425880698[42] = 0.0;
   out_6815133486425880698[43] = 0.0;
   out_6815133486425880698[44] = 0.0;
   out_6815133486425880698[45] = 0.0;
   out_6815133486425880698[46] = 0.0;
   out_6815133486425880698[47] = 0.0;
   out_6815133486425880698[48] = 0.0;
   out_6815133486425880698[49] = 0.0;
   out_6815133486425880698[50] = 0.0;
   out_6815133486425880698[51] = 0.0;
   out_6815133486425880698[52] = 0.0;
   out_6815133486425880698[53] = 0.0;
   out_6815133486425880698[54] = 0.0;
   out_6815133486425880698[55] = 0.0;
   out_6815133486425880698[56] = 0.0;
   out_6815133486425880698[57] = 1.0;
   out_6815133486425880698[58] = 0.0;
   out_6815133486425880698[59] = 0.0;
   out_6815133486425880698[60] = 0.0;
   out_6815133486425880698[61] = 0.0;
   out_6815133486425880698[62] = 0.0;
   out_6815133486425880698[63] = 0.0;
   out_6815133486425880698[64] = 0.0;
   out_6815133486425880698[65] = 0.0;
   out_6815133486425880698[66] = 0.0;
   out_6815133486425880698[67] = 0.0;
   out_6815133486425880698[68] = 0.0;
   out_6815133486425880698[69] = 0.0;
   out_6815133486425880698[70] = 0.0;
   out_6815133486425880698[71] = 0.0;
   out_6815133486425880698[72] = 0.0;
   out_6815133486425880698[73] = 0.0;
   out_6815133486425880698[74] = 0.0;
   out_6815133486425880698[75] = 0.0;
   out_6815133486425880698[76] = 1.0;
   out_6815133486425880698[77] = 0.0;
   out_6815133486425880698[78] = 0.0;
   out_6815133486425880698[79] = 0.0;
   out_6815133486425880698[80] = 0.0;
   out_6815133486425880698[81] = 0.0;
   out_6815133486425880698[82] = 0.0;
   out_6815133486425880698[83] = 0.0;
   out_6815133486425880698[84] = 0.0;
   out_6815133486425880698[85] = 0.0;
   out_6815133486425880698[86] = 0.0;
   out_6815133486425880698[87] = 0.0;
   out_6815133486425880698[88] = 0.0;
   out_6815133486425880698[89] = 0.0;
   out_6815133486425880698[90] = 0.0;
   out_6815133486425880698[91] = 0.0;
   out_6815133486425880698[92] = 0.0;
   out_6815133486425880698[93] = 0.0;
   out_6815133486425880698[94] = 0.0;
   out_6815133486425880698[95] = 1.0;
   out_6815133486425880698[96] = 0.0;
   out_6815133486425880698[97] = 0.0;
   out_6815133486425880698[98] = 0.0;
   out_6815133486425880698[99] = 0.0;
   out_6815133486425880698[100] = 0.0;
   out_6815133486425880698[101] = 0.0;
   out_6815133486425880698[102] = 0.0;
   out_6815133486425880698[103] = 0.0;
   out_6815133486425880698[104] = 0.0;
   out_6815133486425880698[105] = 0.0;
   out_6815133486425880698[106] = 0.0;
   out_6815133486425880698[107] = 0.0;
   out_6815133486425880698[108] = 0.0;
   out_6815133486425880698[109] = 0.0;
   out_6815133486425880698[110] = 0.0;
   out_6815133486425880698[111] = 0.0;
   out_6815133486425880698[112] = 0.0;
   out_6815133486425880698[113] = 0.0;
   out_6815133486425880698[114] = 1.0;
   out_6815133486425880698[115] = 0.0;
   out_6815133486425880698[116] = 0.0;
   out_6815133486425880698[117] = 0.0;
   out_6815133486425880698[118] = 0.0;
   out_6815133486425880698[119] = 0.0;
   out_6815133486425880698[120] = 0.0;
   out_6815133486425880698[121] = 0.0;
   out_6815133486425880698[122] = 0.0;
   out_6815133486425880698[123] = 0.0;
   out_6815133486425880698[124] = 0.0;
   out_6815133486425880698[125] = 0.0;
   out_6815133486425880698[126] = 0.0;
   out_6815133486425880698[127] = 0.0;
   out_6815133486425880698[128] = 0.0;
   out_6815133486425880698[129] = 0.0;
   out_6815133486425880698[130] = 0.0;
   out_6815133486425880698[131] = 0.0;
   out_6815133486425880698[132] = 0.0;
   out_6815133486425880698[133] = 1.0;
   out_6815133486425880698[134] = 0.0;
   out_6815133486425880698[135] = 0.0;
   out_6815133486425880698[136] = 0.0;
   out_6815133486425880698[137] = 0.0;
   out_6815133486425880698[138] = 0.0;
   out_6815133486425880698[139] = 0.0;
   out_6815133486425880698[140] = 0.0;
   out_6815133486425880698[141] = 0.0;
   out_6815133486425880698[142] = 0.0;
   out_6815133486425880698[143] = 0.0;
   out_6815133486425880698[144] = 0.0;
   out_6815133486425880698[145] = 0.0;
   out_6815133486425880698[146] = 0.0;
   out_6815133486425880698[147] = 0.0;
   out_6815133486425880698[148] = 0.0;
   out_6815133486425880698[149] = 0.0;
   out_6815133486425880698[150] = 0.0;
   out_6815133486425880698[151] = 0.0;
   out_6815133486425880698[152] = 1.0;
   out_6815133486425880698[153] = 0.0;
   out_6815133486425880698[154] = 0.0;
   out_6815133486425880698[155] = 0.0;
   out_6815133486425880698[156] = 0.0;
   out_6815133486425880698[157] = 0.0;
   out_6815133486425880698[158] = 0.0;
   out_6815133486425880698[159] = 0.0;
   out_6815133486425880698[160] = 0.0;
   out_6815133486425880698[161] = 0.0;
   out_6815133486425880698[162] = 0.0;
   out_6815133486425880698[163] = 0.0;
   out_6815133486425880698[164] = 0.0;
   out_6815133486425880698[165] = 0.0;
   out_6815133486425880698[166] = 0.0;
   out_6815133486425880698[167] = 0.0;
   out_6815133486425880698[168] = 0.0;
   out_6815133486425880698[169] = 0.0;
   out_6815133486425880698[170] = 0.0;
   out_6815133486425880698[171] = 1.0;
   out_6815133486425880698[172] = 0.0;
   out_6815133486425880698[173] = 0.0;
   out_6815133486425880698[174] = 0.0;
   out_6815133486425880698[175] = 0.0;
   out_6815133486425880698[176] = 0.0;
   out_6815133486425880698[177] = 0.0;
   out_6815133486425880698[178] = 0.0;
   out_6815133486425880698[179] = 0.0;
   out_6815133486425880698[180] = 0.0;
   out_6815133486425880698[181] = 0.0;
   out_6815133486425880698[182] = 0.0;
   out_6815133486425880698[183] = 0.0;
   out_6815133486425880698[184] = 0.0;
   out_6815133486425880698[185] = 0.0;
   out_6815133486425880698[186] = 0.0;
   out_6815133486425880698[187] = 0.0;
   out_6815133486425880698[188] = 0.0;
   out_6815133486425880698[189] = 0.0;
   out_6815133486425880698[190] = 1.0;
   out_6815133486425880698[191] = 0.0;
   out_6815133486425880698[192] = 0.0;
   out_6815133486425880698[193] = 0.0;
   out_6815133486425880698[194] = 0.0;
   out_6815133486425880698[195] = 0.0;
   out_6815133486425880698[196] = 0.0;
   out_6815133486425880698[197] = 0.0;
   out_6815133486425880698[198] = 0.0;
   out_6815133486425880698[199] = 0.0;
   out_6815133486425880698[200] = 0.0;
   out_6815133486425880698[201] = 0.0;
   out_6815133486425880698[202] = 0.0;
   out_6815133486425880698[203] = 0.0;
   out_6815133486425880698[204] = 0.0;
   out_6815133486425880698[205] = 0.0;
   out_6815133486425880698[206] = 0.0;
   out_6815133486425880698[207] = 0.0;
   out_6815133486425880698[208] = 0.0;
   out_6815133486425880698[209] = 1.0;
   out_6815133486425880698[210] = 0.0;
   out_6815133486425880698[211] = 0.0;
   out_6815133486425880698[212] = 0.0;
   out_6815133486425880698[213] = 0.0;
   out_6815133486425880698[214] = 0.0;
   out_6815133486425880698[215] = 0.0;
   out_6815133486425880698[216] = 0.0;
   out_6815133486425880698[217] = 0.0;
   out_6815133486425880698[218] = 0.0;
   out_6815133486425880698[219] = 0.0;
   out_6815133486425880698[220] = 0.0;
   out_6815133486425880698[221] = 0.0;
   out_6815133486425880698[222] = 0.0;
   out_6815133486425880698[223] = 0.0;
   out_6815133486425880698[224] = 0.0;
   out_6815133486425880698[225] = 0.0;
   out_6815133486425880698[226] = 0.0;
   out_6815133486425880698[227] = 0.0;
   out_6815133486425880698[228] = 1.0;
   out_6815133486425880698[229] = 0.0;
   out_6815133486425880698[230] = 0.0;
   out_6815133486425880698[231] = 0.0;
   out_6815133486425880698[232] = 0.0;
   out_6815133486425880698[233] = 0.0;
   out_6815133486425880698[234] = 0.0;
   out_6815133486425880698[235] = 0.0;
   out_6815133486425880698[236] = 0.0;
   out_6815133486425880698[237] = 0.0;
   out_6815133486425880698[238] = 0.0;
   out_6815133486425880698[239] = 0.0;
   out_6815133486425880698[240] = 0.0;
   out_6815133486425880698[241] = 0.0;
   out_6815133486425880698[242] = 0.0;
   out_6815133486425880698[243] = 0.0;
   out_6815133486425880698[244] = 0.0;
   out_6815133486425880698[245] = 0.0;
   out_6815133486425880698[246] = 0.0;
   out_6815133486425880698[247] = 1.0;
   out_6815133486425880698[248] = 0.0;
   out_6815133486425880698[249] = 0.0;
   out_6815133486425880698[250] = 0.0;
   out_6815133486425880698[251] = 0.0;
   out_6815133486425880698[252] = 0.0;
   out_6815133486425880698[253] = 0.0;
   out_6815133486425880698[254] = 0.0;
   out_6815133486425880698[255] = 0.0;
   out_6815133486425880698[256] = 0.0;
   out_6815133486425880698[257] = 0.0;
   out_6815133486425880698[258] = 0.0;
   out_6815133486425880698[259] = 0.0;
   out_6815133486425880698[260] = 0.0;
   out_6815133486425880698[261] = 0.0;
   out_6815133486425880698[262] = 0.0;
   out_6815133486425880698[263] = 0.0;
   out_6815133486425880698[264] = 0.0;
   out_6815133486425880698[265] = 0.0;
   out_6815133486425880698[266] = 1.0;
   out_6815133486425880698[267] = 0.0;
   out_6815133486425880698[268] = 0.0;
   out_6815133486425880698[269] = 0.0;
   out_6815133486425880698[270] = 0.0;
   out_6815133486425880698[271] = 0.0;
   out_6815133486425880698[272] = 0.0;
   out_6815133486425880698[273] = 0.0;
   out_6815133486425880698[274] = 0.0;
   out_6815133486425880698[275] = 0.0;
   out_6815133486425880698[276] = 0.0;
   out_6815133486425880698[277] = 0.0;
   out_6815133486425880698[278] = 0.0;
   out_6815133486425880698[279] = 0.0;
   out_6815133486425880698[280] = 0.0;
   out_6815133486425880698[281] = 0.0;
   out_6815133486425880698[282] = 0.0;
   out_6815133486425880698[283] = 0.0;
   out_6815133486425880698[284] = 0.0;
   out_6815133486425880698[285] = 1.0;
   out_6815133486425880698[286] = 0.0;
   out_6815133486425880698[287] = 0.0;
   out_6815133486425880698[288] = 0.0;
   out_6815133486425880698[289] = 0.0;
   out_6815133486425880698[290] = 0.0;
   out_6815133486425880698[291] = 0.0;
   out_6815133486425880698[292] = 0.0;
   out_6815133486425880698[293] = 0.0;
   out_6815133486425880698[294] = 0.0;
   out_6815133486425880698[295] = 0.0;
   out_6815133486425880698[296] = 0.0;
   out_6815133486425880698[297] = 0.0;
   out_6815133486425880698[298] = 0.0;
   out_6815133486425880698[299] = 0.0;
   out_6815133486425880698[300] = 0.0;
   out_6815133486425880698[301] = 0.0;
   out_6815133486425880698[302] = 0.0;
   out_6815133486425880698[303] = 0.0;
   out_6815133486425880698[304] = 1.0;
   out_6815133486425880698[305] = 0.0;
   out_6815133486425880698[306] = 0.0;
   out_6815133486425880698[307] = 0.0;
   out_6815133486425880698[308] = 0.0;
   out_6815133486425880698[309] = 0.0;
   out_6815133486425880698[310] = 0.0;
   out_6815133486425880698[311] = 0.0;
   out_6815133486425880698[312] = 0.0;
   out_6815133486425880698[313] = 0.0;
   out_6815133486425880698[314] = 0.0;
   out_6815133486425880698[315] = 0.0;
   out_6815133486425880698[316] = 0.0;
   out_6815133486425880698[317] = 0.0;
   out_6815133486425880698[318] = 0.0;
   out_6815133486425880698[319] = 0.0;
   out_6815133486425880698[320] = 0.0;
   out_6815133486425880698[321] = 0.0;
   out_6815133486425880698[322] = 0.0;
   out_6815133486425880698[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_9021574645940571755) {
   out_9021574645940571755[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_9021574645940571755[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_9021574645940571755[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_9021574645940571755[3] = dt*state[12] + state[3];
   out_9021574645940571755[4] = dt*state[13] + state[4];
   out_9021574645940571755[5] = dt*state[14] + state[5];
   out_9021574645940571755[6] = state[6];
   out_9021574645940571755[7] = state[7];
   out_9021574645940571755[8] = state[8];
   out_9021574645940571755[9] = state[9];
   out_9021574645940571755[10] = state[10];
   out_9021574645940571755[11] = state[11];
   out_9021574645940571755[12] = state[12];
   out_9021574645940571755[13] = state[13];
   out_9021574645940571755[14] = state[14];
   out_9021574645940571755[15] = state[15];
   out_9021574645940571755[16] = state[16];
   out_9021574645940571755[17] = state[17];
}
void F_fun(double *state, double dt, double *out_3099173047685172784) {
   out_3099173047685172784[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3099173047685172784[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3099173047685172784[2] = 0;
   out_3099173047685172784[3] = 0;
   out_3099173047685172784[4] = 0;
   out_3099173047685172784[5] = 0;
   out_3099173047685172784[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3099173047685172784[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3099173047685172784[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3099173047685172784[9] = 0;
   out_3099173047685172784[10] = 0;
   out_3099173047685172784[11] = 0;
   out_3099173047685172784[12] = 0;
   out_3099173047685172784[13] = 0;
   out_3099173047685172784[14] = 0;
   out_3099173047685172784[15] = 0;
   out_3099173047685172784[16] = 0;
   out_3099173047685172784[17] = 0;
   out_3099173047685172784[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3099173047685172784[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3099173047685172784[20] = 0;
   out_3099173047685172784[21] = 0;
   out_3099173047685172784[22] = 0;
   out_3099173047685172784[23] = 0;
   out_3099173047685172784[24] = 0;
   out_3099173047685172784[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3099173047685172784[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3099173047685172784[27] = 0;
   out_3099173047685172784[28] = 0;
   out_3099173047685172784[29] = 0;
   out_3099173047685172784[30] = 0;
   out_3099173047685172784[31] = 0;
   out_3099173047685172784[32] = 0;
   out_3099173047685172784[33] = 0;
   out_3099173047685172784[34] = 0;
   out_3099173047685172784[35] = 0;
   out_3099173047685172784[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3099173047685172784[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3099173047685172784[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3099173047685172784[39] = 0;
   out_3099173047685172784[40] = 0;
   out_3099173047685172784[41] = 0;
   out_3099173047685172784[42] = 0;
   out_3099173047685172784[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3099173047685172784[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3099173047685172784[45] = 0;
   out_3099173047685172784[46] = 0;
   out_3099173047685172784[47] = 0;
   out_3099173047685172784[48] = 0;
   out_3099173047685172784[49] = 0;
   out_3099173047685172784[50] = 0;
   out_3099173047685172784[51] = 0;
   out_3099173047685172784[52] = 0;
   out_3099173047685172784[53] = 0;
   out_3099173047685172784[54] = 0;
   out_3099173047685172784[55] = 0;
   out_3099173047685172784[56] = 0;
   out_3099173047685172784[57] = 1;
   out_3099173047685172784[58] = 0;
   out_3099173047685172784[59] = 0;
   out_3099173047685172784[60] = 0;
   out_3099173047685172784[61] = 0;
   out_3099173047685172784[62] = 0;
   out_3099173047685172784[63] = 0;
   out_3099173047685172784[64] = 0;
   out_3099173047685172784[65] = 0;
   out_3099173047685172784[66] = dt;
   out_3099173047685172784[67] = 0;
   out_3099173047685172784[68] = 0;
   out_3099173047685172784[69] = 0;
   out_3099173047685172784[70] = 0;
   out_3099173047685172784[71] = 0;
   out_3099173047685172784[72] = 0;
   out_3099173047685172784[73] = 0;
   out_3099173047685172784[74] = 0;
   out_3099173047685172784[75] = 0;
   out_3099173047685172784[76] = 1;
   out_3099173047685172784[77] = 0;
   out_3099173047685172784[78] = 0;
   out_3099173047685172784[79] = 0;
   out_3099173047685172784[80] = 0;
   out_3099173047685172784[81] = 0;
   out_3099173047685172784[82] = 0;
   out_3099173047685172784[83] = 0;
   out_3099173047685172784[84] = 0;
   out_3099173047685172784[85] = dt;
   out_3099173047685172784[86] = 0;
   out_3099173047685172784[87] = 0;
   out_3099173047685172784[88] = 0;
   out_3099173047685172784[89] = 0;
   out_3099173047685172784[90] = 0;
   out_3099173047685172784[91] = 0;
   out_3099173047685172784[92] = 0;
   out_3099173047685172784[93] = 0;
   out_3099173047685172784[94] = 0;
   out_3099173047685172784[95] = 1;
   out_3099173047685172784[96] = 0;
   out_3099173047685172784[97] = 0;
   out_3099173047685172784[98] = 0;
   out_3099173047685172784[99] = 0;
   out_3099173047685172784[100] = 0;
   out_3099173047685172784[101] = 0;
   out_3099173047685172784[102] = 0;
   out_3099173047685172784[103] = 0;
   out_3099173047685172784[104] = dt;
   out_3099173047685172784[105] = 0;
   out_3099173047685172784[106] = 0;
   out_3099173047685172784[107] = 0;
   out_3099173047685172784[108] = 0;
   out_3099173047685172784[109] = 0;
   out_3099173047685172784[110] = 0;
   out_3099173047685172784[111] = 0;
   out_3099173047685172784[112] = 0;
   out_3099173047685172784[113] = 0;
   out_3099173047685172784[114] = 1;
   out_3099173047685172784[115] = 0;
   out_3099173047685172784[116] = 0;
   out_3099173047685172784[117] = 0;
   out_3099173047685172784[118] = 0;
   out_3099173047685172784[119] = 0;
   out_3099173047685172784[120] = 0;
   out_3099173047685172784[121] = 0;
   out_3099173047685172784[122] = 0;
   out_3099173047685172784[123] = 0;
   out_3099173047685172784[124] = 0;
   out_3099173047685172784[125] = 0;
   out_3099173047685172784[126] = 0;
   out_3099173047685172784[127] = 0;
   out_3099173047685172784[128] = 0;
   out_3099173047685172784[129] = 0;
   out_3099173047685172784[130] = 0;
   out_3099173047685172784[131] = 0;
   out_3099173047685172784[132] = 0;
   out_3099173047685172784[133] = 1;
   out_3099173047685172784[134] = 0;
   out_3099173047685172784[135] = 0;
   out_3099173047685172784[136] = 0;
   out_3099173047685172784[137] = 0;
   out_3099173047685172784[138] = 0;
   out_3099173047685172784[139] = 0;
   out_3099173047685172784[140] = 0;
   out_3099173047685172784[141] = 0;
   out_3099173047685172784[142] = 0;
   out_3099173047685172784[143] = 0;
   out_3099173047685172784[144] = 0;
   out_3099173047685172784[145] = 0;
   out_3099173047685172784[146] = 0;
   out_3099173047685172784[147] = 0;
   out_3099173047685172784[148] = 0;
   out_3099173047685172784[149] = 0;
   out_3099173047685172784[150] = 0;
   out_3099173047685172784[151] = 0;
   out_3099173047685172784[152] = 1;
   out_3099173047685172784[153] = 0;
   out_3099173047685172784[154] = 0;
   out_3099173047685172784[155] = 0;
   out_3099173047685172784[156] = 0;
   out_3099173047685172784[157] = 0;
   out_3099173047685172784[158] = 0;
   out_3099173047685172784[159] = 0;
   out_3099173047685172784[160] = 0;
   out_3099173047685172784[161] = 0;
   out_3099173047685172784[162] = 0;
   out_3099173047685172784[163] = 0;
   out_3099173047685172784[164] = 0;
   out_3099173047685172784[165] = 0;
   out_3099173047685172784[166] = 0;
   out_3099173047685172784[167] = 0;
   out_3099173047685172784[168] = 0;
   out_3099173047685172784[169] = 0;
   out_3099173047685172784[170] = 0;
   out_3099173047685172784[171] = 1;
   out_3099173047685172784[172] = 0;
   out_3099173047685172784[173] = 0;
   out_3099173047685172784[174] = 0;
   out_3099173047685172784[175] = 0;
   out_3099173047685172784[176] = 0;
   out_3099173047685172784[177] = 0;
   out_3099173047685172784[178] = 0;
   out_3099173047685172784[179] = 0;
   out_3099173047685172784[180] = 0;
   out_3099173047685172784[181] = 0;
   out_3099173047685172784[182] = 0;
   out_3099173047685172784[183] = 0;
   out_3099173047685172784[184] = 0;
   out_3099173047685172784[185] = 0;
   out_3099173047685172784[186] = 0;
   out_3099173047685172784[187] = 0;
   out_3099173047685172784[188] = 0;
   out_3099173047685172784[189] = 0;
   out_3099173047685172784[190] = 1;
   out_3099173047685172784[191] = 0;
   out_3099173047685172784[192] = 0;
   out_3099173047685172784[193] = 0;
   out_3099173047685172784[194] = 0;
   out_3099173047685172784[195] = 0;
   out_3099173047685172784[196] = 0;
   out_3099173047685172784[197] = 0;
   out_3099173047685172784[198] = 0;
   out_3099173047685172784[199] = 0;
   out_3099173047685172784[200] = 0;
   out_3099173047685172784[201] = 0;
   out_3099173047685172784[202] = 0;
   out_3099173047685172784[203] = 0;
   out_3099173047685172784[204] = 0;
   out_3099173047685172784[205] = 0;
   out_3099173047685172784[206] = 0;
   out_3099173047685172784[207] = 0;
   out_3099173047685172784[208] = 0;
   out_3099173047685172784[209] = 1;
   out_3099173047685172784[210] = 0;
   out_3099173047685172784[211] = 0;
   out_3099173047685172784[212] = 0;
   out_3099173047685172784[213] = 0;
   out_3099173047685172784[214] = 0;
   out_3099173047685172784[215] = 0;
   out_3099173047685172784[216] = 0;
   out_3099173047685172784[217] = 0;
   out_3099173047685172784[218] = 0;
   out_3099173047685172784[219] = 0;
   out_3099173047685172784[220] = 0;
   out_3099173047685172784[221] = 0;
   out_3099173047685172784[222] = 0;
   out_3099173047685172784[223] = 0;
   out_3099173047685172784[224] = 0;
   out_3099173047685172784[225] = 0;
   out_3099173047685172784[226] = 0;
   out_3099173047685172784[227] = 0;
   out_3099173047685172784[228] = 1;
   out_3099173047685172784[229] = 0;
   out_3099173047685172784[230] = 0;
   out_3099173047685172784[231] = 0;
   out_3099173047685172784[232] = 0;
   out_3099173047685172784[233] = 0;
   out_3099173047685172784[234] = 0;
   out_3099173047685172784[235] = 0;
   out_3099173047685172784[236] = 0;
   out_3099173047685172784[237] = 0;
   out_3099173047685172784[238] = 0;
   out_3099173047685172784[239] = 0;
   out_3099173047685172784[240] = 0;
   out_3099173047685172784[241] = 0;
   out_3099173047685172784[242] = 0;
   out_3099173047685172784[243] = 0;
   out_3099173047685172784[244] = 0;
   out_3099173047685172784[245] = 0;
   out_3099173047685172784[246] = 0;
   out_3099173047685172784[247] = 1;
   out_3099173047685172784[248] = 0;
   out_3099173047685172784[249] = 0;
   out_3099173047685172784[250] = 0;
   out_3099173047685172784[251] = 0;
   out_3099173047685172784[252] = 0;
   out_3099173047685172784[253] = 0;
   out_3099173047685172784[254] = 0;
   out_3099173047685172784[255] = 0;
   out_3099173047685172784[256] = 0;
   out_3099173047685172784[257] = 0;
   out_3099173047685172784[258] = 0;
   out_3099173047685172784[259] = 0;
   out_3099173047685172784[260] = 0;
   out_3099173047685172784[261] = 0;
   out_3099173047685172784[262] = 0;
   out_3099173047685172784[263] = 0;
   out_3099173047685172784[264] = 0;
   out_3099173047685172784[265] = 0;
   out_3099173047685172784[266] = 1;
   out_3099173047685172784[267] = 0;
   out_3099173047685172784[268] = 0;
   out_3099173047685172784[269] = 0;
   out_3099173047685172784[270] = 0;
   out_3099173047685172784[271] = 0;
   out_3099173047685172784[272] = 0;
   out_3099173047685172784[273] = 0;
   out_3099173047685172784[274] = 0;
   out_3099173047685172784[275] = 0;
   out_3099173047685172784[276] = 0;
   out_3099173047685172784[277] = 0;
   out_3099173047685172784[278] = 0;
   out_3099173047685172784[279] = 0;
   out_3099173047685172784[280] = 0;
   out_3099173047685172784[281] = 0;
   out_3099173047685172784[282] = 0;
   out_3099173047685172784[283] = 0;
   out_3099173047685172784[284] = 0;
   out_3099173047685172784[285] = 1;
   out_3099173047685172784[286] = 0;
   out_3099173047685172784[287] = 0;
   out_3099173047685172784[288] = 0;
   out_3099173047685172784[289] = 0;
   out_3099173047685172784[290] = 0;
   out_3099173047685172784[291] = 0;
   out_3099173047685172784[292] = 0;
   out_3099173047685172784[293] = 0;
   out_3099173047685172784[294] = 0;
   out_3099173047685172784[295] = 0;
   out_3099173047685172784[296] = 0;
   out_3099173047685172784[297] = 0;
   out_3099173047685172784[298] = 0;
   out_3099173047685172784[299] = 0;
   out_3099173047685172784[300] = 0;
   out_3099173047685172784[301] = 0;
   out_3099173047685172784[302] = 0;
   out_3099173047685172784[303] = 0;
   out_3099173047685172784[304] = 1;
   out_3099173047685172784[305] = 0;
   out_3099173047685172784[306] = 0;
   out_3099173047685172784[307] = 0;
   out_3099173047685172784[308] = 0;
   out_3099173047685172784[309] = 0;
   out_3099173047685172784[310] = 0;
   out_3099173047685172784[311] = 0;
   out_3099173047685172784[312] = 0;
   out_3099173047685172784[313] = 0;
   out_3099173047685172784[314] = 0;
   out_3099173047685172784[315] = 0;
   out_3099173047685172784[316] = 0;
   out_3099173047685172784[317] = 0;
   out_3099173047685172784[318] = 0;
   out_3099173047685172784[319] = 0;
   out_3099173047685172784[320] = 0;
   out_3099173047685172784[321] = 0;
   out_3099173047685172784[322] = 0;
   out_3099173047685172784[323] = 1;
}
void h_4(double *state, double *unused, double *out_1119412315917980472) {
   out_1119412315917980472[0] = state[6] + state[9];
   out_1119412315917980472[1] = state[7] + state[10];
   out_1119412315917980472[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_5617186004542982594) {
   out_5617186004542982594[0] = 0;
   out_5617186004542982594[1] = 0;
   out_5617186004542982594[2] = 0;
   out_5617186004542982594[3] = 0;
   out_5617186004542982594[4] = 0;
   out_5617186004542982594[5] = 0;
   out_5617186004542982594[6] = 1;
   out_5617186004542982594[7] = 0;
   out_5617186004542982594[8] = 0;
   out_5617186004542982594[9] = 1;
   out_5617186004542982594[10] = 0;
   out_5617186004542982594[11] = 0;
   out_5617186004542982594[12] = 0;
   out_5617186004542982594[13] = 0;
   out_5617186004542982594[14] = 0;
   out_5617186004542982594[15] = 0;
   out_5617186004542982594[16] = 0;
   out_5617186004542982594[17] = 0;
   out_5617186004542982594[18] = 0;
   out_5617186004542982594[19] = 0;
   out_5617186004542982594[20] = 0;
   out_5617186004542982594[21] = 0;
   out_5617186004542982594[22] = 0;
   out_5617186004542982594[23] = 0;
   out_5617186004542982594[24] = 0;
   out_5617186004542982594[25] = 1;
   out_5617186004542982594[26] = 0;
   out_5617186004542982594[27] = 0;
   out_5617186004542982594[28] = 1;
   out_5617186004542982594[29] = 0;
   out_5617186004542982594[30] = 0;
   out_5617186004542982594[31] = 0;
   out_5617186004542982594[32] = 0;
   out_5617186004542982594[33] = 0;
   out_5617186004542982594[34] = 0;
   out_5617186004542982594[35] = 0;
   out_5617186004542982594[36] = 0;
   out_5617186004542982594[37] = 0;
   out_5617186004542982594[38] = 0;
   out_5617186004542982594[39] = 0;
   out_5617186004542982594[40] = 0;
   out_5617186004542982594[41] = 0;
   out_5617186004542982594[42] = 0;
   out_5617186004542982594[43] = 0;
   out_5617186004542982594[44] = 1;
   out_5617186004542982594[45] = 0;
   out_5617186004542982594[46] = 0;
   out_5617186004542982594[47] = 1;
   out_5617186004542982594[48] = 0;
   out_5617186004542982594[49] = 0;
   out_5617186004542982594[50] = 0;
   out_5617186004542982594[51] = 0;
   out_5617186004542982594[52] = 0;
   out_5617186004542982594[53] = 0;
}
void h_10(double *state, double *unused, double *out_855861911657187375) {
   out_855861911657187375[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_855861911657187375[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_855861911657187375[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_3251280408350865517) {
   out_3251280408350865517[0] = 0;
   out_3251280408350865517[1] = 9.8100000000000005*cos(state[1]);
   out_3251280408350865517[2] = 0;
   out_3251280408350865517[3] = 0;
   out_3251280408350865517[4] = -state[8];
   out_3251280408350865517[5] = state[7];
   out_3251280408350865517[6] = 0;
   out_3251280408350865517[7] = state[5];
   out_3251280408350865517[8] = -state[4];
   out_3251280408350865517[9] = 0;
   out_3251280408350865517[10] = 0;
   out_3251280408350865517[11] = 0;
   out_3251280408350865517[12] = 1;
   out_3251280408350865517[13] = 0;
   out_3251280408350865517[14] = 0;
   out_3251280408350865517[15] = 1;
   out_3251280408350865517[16] = 0;
   out_3251280408350865517[17] = 0;
   out_3251280408350865517[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_3251280408350865517[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_3251280408350865517[20] = 0;
   out_3251280408350865517[21] = state[8];
   out_3251280408350865517[22] = 0;
   out_3251280408350865517[23] = -state[6];
   out_3251280408350865517[24] = -state[5];
   out_3251280408350865517[25] = 0;
   out_3251280408350865517[26] = state[3];
   out_3251280408350865517[27] = 0;
   out_3251280408350865517[28] = 0;
   out_3251280408350865517[29] = 0;
   out_3251280408350865517[30] = 0;
   out_3251280408350865517[31] = 1;
   out_3251280408350865517[32] = 0;
   out_3251280408350865517[33] = 0;
   out_3251280408350865517[34] = 1;
   out_3251280408350865517[35] = 0;
   out_3251280408350865517[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_3251280408350865517[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_3251280408350865517[38] = 0;
   out_3251280408350865517[39] = -state[7];
   out_3251280408350865517[40] = state[6];
   out_3251280408350865517[41] = 0;
   out_3251280408350865517[42] = state[4];
   out_3251280408350865517[43] = -state[3];
   out_3251280408350865517[44] = 0;
   out_3251280408350865517[45] = 0;
   out_3251280408350865517[46] = 0;
   out_3251280408350865517[47] = 0;
   out_3251280408350865517[48] = 0;
   out_3251280408350865517[49] = 0;
   out_3251280408350865517[50] = 1;
   out_3251280408350865517[51] = 0;
   out_3251280408350865517[52] = 0;
   out_3251280408350865517[53] = 1;
}
void h_13(double *state, double *unused, double *out_967239126347344588) {
   out_967239126347344588[0] = state[3];
   out_967239126347344588[1] = state[4];
   out_967239126347344588[2] = state[5];
}
void H_13(double *state, double *unused, double *out_2404912179210649793) {
   out_2404912179210649793[0] = 0;
   out_2404912179210649793[1] = 0;
   out_2404912179210649793[2] = 0;
   out_2404912179210649793[3] = 1;
   out_2404912179210649793[4] = 0;
   out_2404912179210649793[5] = 0;
   out_2404912179210649793[6] = 0;
   out_2404912179210649793[7] = 0;
   out_2404912179210649793[8] = 0;
   out_2404912179210649793[9] = 0;
   out_2404912179210649793[10] = 0;
   out_2404912179210649793[11] = 0;
   out_2404912179210649793[12] = 0;
   out_2404912179210649793[13] = 0;
   out_2404912179210649793[14] = 0;
   out_2404912179210649793[15] = 0;
   out_2404912179210649793[16] = 0;
   out_2404912179210649793[17] = 0;
   out_2404912179210649793[18] = 0;
   out_2404912179210649793[19] = 0;
   out_2404912179210649793[20] = 0;
   out_2404912179210649793[21] = 0;
   out_2404912179210649793[22] = 1;
   out_2404912179210649793[23] = 0;
   out_2404912179210649793[24] = 0;
   out_2404912179210649793[25] = 0;
   out_2404912179210649793[26] = 0;
   out_2404912179210649793[27] = 0;
   out_2404912179210649793[28] = 0;
   out_2404912179210649793[29] = 0;
   out_2404912179210649793[30] = 0;
   out_2404912179210649793[31] = 0;
   out_2404912179210649793[32] = 0;
   out_2404912179210649793[33] = 0;
   out_2404912179210649793[34] = 0;
   out_2404912179210649793[35] = 0;
   out_2404912179210649793[36] = 0;
   out_2404912179210649793[37] = 0;
   out_2404912179210649793[38] = 0;
   out_2404912179210649793[39] = 0;
   out_2404912179210649793[40] = 0;
   out_2404912179210649793[41] = 1;
   out_2404912179210649793[42] = 0;
   out_2404912179210649793[43] = 0;
   out_2404912179210649793[44] = 0;
   out_2404912179210649793[45] = 0;
   out_2404912179210649793[46] = 0;
   out_2404912179210649793[47] = 0;
   out_2404912179210649793[48] = 0;
   out_2404912179210649793[49] = 0;
   out_2404912179210649793[50] = 0;
   out_2404912179210649793[51] = 0;
   out_2404912179210649793[52] = 0;
   out_2404912179210649793[53] = 0;
}
void h_14(double *state, double *unused, double *out_3919564133708897047) {
   out_3919564133708897047[0] = state[6];
   out_3919564133708897047[1] = state[7];
   out_3919564133708897047[2] = state[8];
}
void H_14(double *state, double *unused, double *out_8699974436838354890) {
   out_8699974436838354890[0] = 0;
   out_8699974436838354890[1] = 0;
   out_8699974436838354890[2] = 0;
   out_8699974436838354890[3] = 0;
   out_8699974436838354890[4] = 0;
   out_8699974436838354890[5] = 0;
   out_8699974436838354890[6] = 1;
   out_8699974436838354890[7] = 0;
   out_8699974436838354890[8] = 0;
   out_8699974436838354890[9] = 0;
   out_8699974436838354890[10] = 0;
   out_8699974436838354890[11] = 0;
   out_8699974436838354890[12] = 0;
   out_8699974436838354890[13] = 0;
   out_8699974436838354890[14] = 0;
   out_8699974436838354890[15] = 0;
   out_8699974436838354890[16] = 0;
   out_8699974436838354890[17] = 0;
   out_8699974436838354890[18] = 0;
   out_8699974436838354890[19] = 0;
   out_8699974436838354890[20] = 0;
   out_8699974436838354890[21] = 0;
   out_8699974436838354890[22] = 0;
   out_8699974436838354890[23] = 0;
   out_8699974436838354890[24] = 0;
   out_8699974436838354890[25] = 1;
   out_8699974436838354890[26] = 0;
   out_8699974436838354890[27] = 0;
   out_8699974436838354890[28] = 0;
   out_8699974436838354890[29] = 0;
   out_8699974436838354890[30] = 0;
   out_8699974436838354890[31] = 0;
   out_8699974436838354890[32] = 0;
   out_8699974436838354890[33] = 0;
   out_8699974436838354890[34] = 0;
   out_8699974436838354890[35] = 0;
   out_8699974436838354890[36] = 0;
   out_8699974436838354890[37] = 0;
   out_8699974436838354890[38] = 0;
   out_8699974436838354890[39] = 0;
   out_8699974436838354890[40] = 0;
   out_8699974436838354890[41] = 0;
   out_8699974436838354890[42] = 0;
   out_8699974436838354890[43] = 0;
   out_8699974436838354890[44] = 1;
   out_8699974436838354890[45] = 0;
   out_8699974436838354890[46] = 0;
   out_8699974436838354890[47] = 0;
   out_8699974436838354890[48] = 0;
   out_8699974436838354890[49] = 0;
   out_8699974436838354890[50] = 0;
   out_8699974436838354890[51] = 0;
   out_8699974436838354890[52] = 0;
   out_8699974436838354890[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_6060222494026744271) {
  err_fun(nom_x, delta_x, out_6060222494026744271);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5478241122510880224) {
  inv_err_fun(nom_x, true_x, out_5478241122510880224);
}
void pose_H_mod_fun(double *state, double *out_6815133486425880698) {
  H_mod_fun(state, out_6815133486425880698);
}
void pose_f_fun(double *state, double dt, double *out_9021574645940571755) {
  f_fun(state,  dt, out_9021574645940571755);
}
void pose_F_fun(double *state, double dt, double *out_3099173047685172784) {
  F_fun(state,  dt, out_3099173047685172784);
}
void pose_h_4(double *state, double *unused, double *out_1119412315917980472) {
  h_4(state, unused, out_1119412315917980472);
}
void pose_H_4(double *state, double *unused, double *out_5617186004542982594) {
  H_4(state, unused, out_5617186004542982594);
}
void pose_h_10(double *state, double *unused, double *out_855861911657187375) {
  h_10(state, unused, out_855861911657187375);
}
void pose_H_10(double *state, double *unused, double *out_3251280408350865517) {
  H_10(state, unused, out_3251280408350865517);
}
void pose_h_13(double *state, double *unused, double *out_967239126347344588) {
  h_13(state, unused, out_967239126347344588);
}
void pose_H_13(double *state, double *unused, double *out_2404912179210649793) {
  H_13(state, unused, out_2404912179210649793);
}
void pose_h_14(double *state, double *unused, double *out_3919564133708897047) {
  h_14(state, unused, out_3919564133708897047);
}
void pose_H_14(double *state, double *unused, double *out_8699974436838354890) {
  H_14(state, unused, out_8699974436838354890);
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
