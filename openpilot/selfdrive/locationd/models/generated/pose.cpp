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
void err_fun(double *nom_x, double *delta_x, double *out_5153690809609871683) {
   out_5153690809609871683[0] = delta_x[0] + nom_x[0];
   out_5153690809609871683[1] = delta_x[1] + nom_x[1];
   out_5153690809609871683[2] = delta_x[2] + nom_x[2];
   out_5153690809609871683[3] = delta_x[3] + nom_x[3];
   out_5153690809609871683[4] = delta_x[4] + nom_x[4];
   out_5153690809609871683[5] = delta_x[5] + nom_x[5];
   out_5153690809609871683[6] = delta_x[6] + nom_x[6];
   out_5153690809609871683[7] = delta_x[7] + nom_x[7];
   out_5153690809609871683[8] = delta_x[8] + nom_x[8];
   out_5153690809609871683[9] = delta_x[9] + nom_x[9];
   out_5153690809609871683[10] = delta_x[10] + nom_x[10];
   out_5153690809609871683[11] = delta_x[11] + nom_x[11];
   out_5153690809609871683[12] = delta_x[12] + nom_x[12];
   out_5153690809609871683[13] = delta_x[13] + nom_x[13];
   out_5153690809609871683[14] = delta_x[14] + nom_x[14];
   out_5153690809609871683[15] = delta_x[15] + nom_x[15];
   out_5153690809609871683[16] = delta_x[16] + nom_x[16];
   out_5153690809609871683[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5824035282483839647) {
   out_5824035282483839647[0] = -nom_x[0] + true_x[0];
   out_5824035282483839647[1] = -nom_x[1] + true_x[1];
   out_5824035282483839647[2] = -nom_x[2] + true_x[2];
   out_5824035282483839647[3] = -nom_x[3] + true_x[3];
   out_5824035282483839647[4] = -nom_x[4] + true_x[4];
   out_5824035282483839647[5] = -nom_x[5] + true_x[5];
   out_5824035282483839647[6] = -nom_x[6] + true_x[6];
   out_5824035282483839647[7] = -nom_x[7] + true_x[7];
   out_5824035282483839647[8] = -nom_x[8] + true_x[8];
   out_5824035282483839647[9] = -nom_x[9] + true_x[9];
   out_5824035282483839647[10] = -nom_x[10] + true_x[10];
   out_5824035282483839647[11] = -nom_x[11] + true_x[11];
   out_5824035282483839647[12] = -nom_x[12] + true_x[12];
   out_5824035282483839647[13] = -nom_x[13] + true_x[13];
   out_5824035282483839647[14] = -nom_x[14] + true_x[14];
   out_5824035282483839647[15] = -nom_x[15] + true_x[15];
   out_5824035282483839647[16] = -nom_x[16] + true_x[16];
   out_5824035282483839647[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5713559263870439236) {
   out_5713559263870439236[0] = 1.0;
   out_5713559263870439236[1] = 0.0;
   out_5713559263870439236[2] = 0.0;
   out_5713559263870439236[3] = 0.0;
   out_5713559263870439236[4] = 0.0;
   out_5713559263870439236[5] = 0.0;
   out_5713559263870439236[6] = 0.0;
   out_5713559263870439236[7] = 0.0;
   out_5713559263870439236[8] = 0.0;
   out_5713559263870439236[9] = 0.0;
   out_5713559263870439236[10] = 0.0;
   out_5713559263870439236[11] = 0.0;
   out_5713559263870439236[12] = 0.0;
   out_5713559263870439236[13] = 0.0;
   out_5713559263870439236[14] = 0.0;
   out_5713559263870439236[15] = 0.0;
   out_5713559263870439236[16] = 0.0;
   out_5713559263870439236[17] = 0.0;
   out_5713559263870439236[18] = 0.0;
   out_5713559263870439236[19] = 1.0;
   out_5713559263870439236[20] = 0.0;
   out_5713559263870439236[21] = 0.0;
   out_5713559263870439236[22] = 0.0;
   out_5713559263870439236[23] = 0.0;
   out_5713559263870439236[24] = 0.0;
   out_5713559263870439236[25] = 0.0;
   out_5713559263870439236[26] = 0.0;
   out_5713559263870439236[27] = 0.0;
   out_5713559263870439236[28] = 0.0;
   out_5713559263870439236[29] = 0.0;
   out_5713559263870439236[30] = 0.0;
   out_5713559263870439236[31] = 0.0;
   out_5713559263870439236[32] = 0.0;
   out_5713559263870439236[33] = 0.0;
   out_5713559263870439236[34] = 0.0;
   out_5713559263870439236[35] = 0.0;
   out_5713559263870439236[36] = 0.0;
   out_5713559263870439236[37] = 0.0;
   out_5713559263870439236[38] = 1.0;
   out_5713559263870439236[39] = 0.0;
   out_5713559263870439236[40] = 0.0;
   out_5713559263870439236[41] = 0.0;
   out_5713559263870439236[42] = 0.0;
   out_5713559263870439236[43] = 0.0;
   out_5713559263870439236[44] = 0.0;
   out_5713559263870439236[45] = 0.0;
   out_5713559263870439236[46] = 0.0;
   out_5713559263870439236[47] = 0.0;
   out_5713559263870439236[48] = 0.0;
   out_5713559263870439236[49] = 0.0;
   out_5713559263870439236[50] = 0.0;
   out_5713559263870439236[51] = 0.0;
   out_5713559263870439236[52] = 0.0;
   out_5713559263870439236[53] = 0.0;
   out_5713559263870439236[54] = 0.0;
   out_5713559263870439236[55] = 0.0;
   out_5713559263870439236[56] = 0.0;
   out_5713559263870439236[57] = 1.0;
   out_5713559263870439236[58] = 0.0;
   out_5713559263870439236[59] = 0.0;
   out_5713559263870439236[60] = 0.0;
   out_5713559263870439236[61] = 0.0;
   out_5713559263870439236[62] = 0.0;
   out_5713559263870439236[63] = 0.0;
   out_5713559263870439236[64] = 0.0;
   out_5713559263870439236[65] = 0.0;
   out_5713559263870439236[66] = 0.0;
   out_5713559263870439236[67] = 0.0;
   out_5713559263870439236[68] = 0.0;
   out_5713559263870439236[69] = 0.0;
   out_5713559263870439236[70] = 0.0;
   out_5713559263870439236[71] = 0.0;
   out_5713559263870439236[72] = 0.0;
   out_5713559263870439236[73] = 0.0;
   out_5713559263870439236[74] = 0.0;
   out_5713559263870439236[75] = 0.0;
   out_5713559263870439236[76] = 1.0;
   out_5713559263870439236[77] = 0.0;
   out_5713559263870439236[78] = 0.0;
   out_5713559263870439236[79] = 0.0;
   out_5713559263870439236[80] = 0.0;
   out_5713559263870439236[81] = 0.0;
   out_5713559263870439236[82] = 0.0;
   out_5713559263870439236[83] = 0.0;
   out_5713559263870439236[84] = 0.0;
   out_5713559263870439236[85] = 0.0;
   out_5713559263870439236[86] = 0.0;
   out_5713559263870439236[87] = 0.0;
   out_5713559263870439236[88] = 0.0;
   out_5713559263870439236[89] = 0.0;
   out_5713559263870439236[90] = 0.0;
   out_5713559263870439236[91] = 0.0;
   out_5713559263870439236[92] = 0.0;
   out_5713559263870439236[93] = 0.0;
   out_5713559263870439236[94] = 0.0;
   out_5713559263870439236[95] = 1.0;
   out_5713559263870439236[96] = 0.0;
   out_5713559263870439236[97] = 0.0;
   out_5713559263870439236[98] = 0.0;
   out_5713559263870439236[99] = 0.0;
   out_5713559263870439236[100] = 0.0;
   out_5713559263870439236[101] = 0.0;
   out_5713559263870439236[102] = 0.0;
   out_5713559263870439236[103] = 0.0;
   out_5713559263870439236[104] = 0.0;
   out_5713559263870439236[105] = 0.0;
   out_5713559263870439236[106] = 0.0;
   out_5713559263870439236[107] = 0.0;
   out_5713559263870439236[108] = 0.0;
   out_5713559263870439236[109] = 0.0;
   out_5713559263870439236[110] = 0.0;
   out_5713559263870439236[111] = 0.0;
   out_5713559263870439236[112] = 0.0;
   out_5713559263870439236[113] = 0.0;
   out_5713559263870439236[114] = 1.0;
   out_5713559263870439236[115] = 0.0;
   out_5713559263870439236[116] = 0.0;
   out_5713559263870439236[117] = 0.0;
   out_5713559263870439236[118] = 0.0;
   out_5713559263870439236[119] = 0.0;
   out_5713559263870439236[120] = 0.0;
   out_5713559263870439236[121] = 0.0;
   out_5713559263870439236[122] = 0.0;
   out_5713559263870439236[123] = 0.0;
   out_5713559263870439236[124] = 0.0;
   out_5713559263870439236[125] = 0.0;
   out_5713559263870439236[126] = 0.0;
   out_5713559263870439236[127] = 0.0;
   out_5713559263870439236[128] = 0.0;
   out_5713559263870439236[129] = 0.0;
   out_5713559263870439236[130] = 0.0;
   out_5713559263870439236[131] = 0.0;
   out_5713559263870439236[132] = 0.0;
   out_5713559263870439236[133] = 1.0;
   out_5713559263870439236[134] = 0.0;
   out_5713559263870439236[135] = 0.0;
   out_5713559263870439236[136] = 0.0;
   out_5713559263870439236[137] = 0.0;
   out_5713559263870439236[138] = 0.0;
   out_5713559263870439236[139] = 0.0;
   out_5713559263870439236[140] = 0.0;
   out_5713559263870439236[141] = 0.0;
   out_5713559263870439236[142] = 0.0;
   out_5713559263870439236[143] = 0.0;
   out_5713559263870439236[144] = 0.0;
   out_5713559263870439236[145] = 0.0;
   out_5713559263870439236[146] = 0.0;
   out_5713559263870439236[147] = 0.0;
   out_5713559263870439236[148] = 0.0;
   out_5713559263870439236[149] = 0.0;
   out_5713559263870439236[150] = 0.0;
   out_5713559263870439236[151] = 0.0;
   out_5713559263870439236[152] = 1.0;
   out_5713559263870439236[153] = 0.0;
   out_5713559263870439236[154] = 0.0;
   out_5713559263870439236[155] = 0.0;
   out_5713559263870439236[156] = 0.0;
   out_5713559263870439236[157] = 0.0;
   out_5713559263870439236[158] = 0.0;
   out_5713559263870439236[159] = 0.0;
   out_5713559263870439236[160] = 0.0;
   out_5713559263870439236[161] = 0.0;
   out_5713559263870439236[162] = 0.0;
   out_5713559263870439236[163] = 0.0;
   out_5713559263870439236[164] = 0.0;
   out_5713559263870439236[165] = 0.0;
   out_5713559263870439236[166] = 0.0;
   out_5713559263870439236[167] = 0.0;
   out_5713559263870439236[168] = 0.0;
   out_5713559263870439236[169] = 0.0;
   out_5713559263870439236[170] = 0.0;
   out_5713559263870439236[171] = 1.0;
   out_5713559263870439236[172] = 0.0;
   out_5713559263870439236[173] = 0.0;
   out_5713559263870439236[174] = 0.0;
   out_5713559263870439236[175] = 0.0;
   out_5713559263870439236[176] = 0.0;
   out_5713559263870439236[177] = 0.0;
   out_5713559263870439236[178] = 0.0;
   out_5713559263870439236[179] = 0.0;
   out_5713559263870439236[180] = 0.0;
   out_5713559263870439236[181] = 0.0;
   out_5713559263870439236[182] = 0.0;
   out_5713559263870439236[183] = 0.0;
   out_5713559263870439236[184] = 0.0;
   out_5713559263870439236[185] = 0.0;
   out_5713559263870439236[186] = 0.0;
   out_5713559263870439236[187] = 0.0;
   out_5713559263870439236[188] = 0.0;
   out_5713559263870439236[189] = 0.0;
   out_5713559263870439236[190] = 1.0;
   out_5713559263870439236[191] = 0.0;
   out_5713559263870439236[192] = 0.0;
   out_5713559263870439236[193] = 0.0;
   out_5713559263870439236[194] = 0.0;
   out_5713559263870439236[195] = 0.0;
   out_5713559263870439236[196] = 0.0;
   out_5713559263870439236[197] = 0.0;
   out_5713559263870439236[198] = 0.0;
   out_5713559263870439236[199] = 0.0;
   out_5713559263870439236[200] = 0.0;
   out_5713559263870439236[201] = 0.0;
   out_5713559263870439236[202] = 0.0;
   out_5713559263870439236[203] = 0.0;
   out_5713559263870439236[204] = 0.0;
   out_5713559263870439236[205] = 0.0;
   out_5713559263870439236[206] = 0.0;
   out_5713559263870439236[207] = 0.0;
   out_5713559263870439236[208] = 0.0;
   out_5713559263870439236[209] = 1.0;
   out_5713559263870439236[210] = 0.0;
   out_5713559263870439236[211] = 0.0;
   out_5713559263870439236[212] = 0.0;
   out_5713559263870439236[213] = 0.0;
   out_5713559263870439236[214] = 0.0;
   out_5713559263870439236[215] = 0.0;
   out_5713559263870439236[216] = 0.0;
   out_5713559263870439236[217] = 0.0;
   out_5713559263870439236[218] = 0.0;
   out_5713559263870439236[219] = 0.0;
   out_5713559263870439236[220] = 0.0;
   out_5713559263870439236[221] = 0.0;
   out_5713559263870439236[222] = 0.0;
   out_5713559263870439236[223] = 0.0;
   out_5713559263870439236[224] = 0.0;
   out_5713559263870439236[225] = 0.0;
   out_5713559263870439236[226] = 0.0;
   out_5713559263870439236[227] = 0.0;
   out_5713559263870439236[228] = 1.0;
   out_5713559263870439236[229] = 0.0;
   out_5713559263870439236[230] = 0.0;
   out_5713559263870439236[231] = 0.0;
   out_5713559263870439236[232] = 0.0;
   out_5713559263870439236[233] = 0.0;
   out_5713559263870439236[234] = 0.0;
   out_5713559263870439236[235] = 0.0;
   out_5713559263870439236[236] = 0.0;
   out_5713559263870439236[237] = 0.0;
   out_5713559263870439236[238] = 0.0;
   out_5713559263870439236[239] = 0.0;
   out_5713559263870439236[240] = 0.0;
   out_5713559263870439236[241] = 0.0;
   out_5713559263870439236[242] = 0.0;
   out_5713559263870439236[243] = 0.0;
   out_5713559263870439236[244] = 0.0;
   out_5713559263870439236[245] = 0.0;
   out_5713559263870439236[246] = 0.0;
   out_5713559263870439236[247] = 1.0;
   out_5713559263870439236[248] = 0.0;
   out_5713559263870439236[249] = 0.0;
   out_5713559263870439236[250] = 0.0;
   out_5713559263870439236[251] = 0.0;
   out_5713559263870439236[252] = 0.0;
   out_5713559263870439236[253] = 0.0;
   out_5713559263870439236[254] = 0.0;
   out_5713559263870439236[255] = 0.0;
   out_5713559263870439236[256] = 0.0;
   out_5713559263870439236[257] = 0.0;
   out_5713559263870439236[258] = 0.0;
   out_5713559263870439236[259] = 0.0;
   out_5713559263870439236[260] = 0.0;
   out_5713559263870439236[261] = 0.0;
   out_5713559263870439236[262] = 0.0;
   out_5713559263870439236[263] = 0.0;
   out_5713559263870439236[264] = 0.0;
   out_5713559263870439236[265] = 0.0;
   out_5713559263870439236[266] = 1.0;
   out_5713559263870439236[267] = 0.0;
   out_5713559263870439236[268] = 0.0;
   out_5713559263870439236[269] = 0.0;
   out_5713559263870439236[270] = 0.0;
   out_5713559263870439236[271] = 0.0;
   out_5713559263870439236[272] = 0.0;
   out_5713559263870439236[273] = 0.0;
   out_5713559263870439236[274] = 0.0;
   out_5713559263870439236[275] = 0.0;
   out_5713559263870439236[276] = 0.0;
   out_5713559263870439236[277] = 0.0;
   out_5713559263870439236[278] = 0.0;
   out_5713559263870439236[279] = 0.0;
   out_5713559263870439236[280] = 0.0;
   out_5713559263870439236[281] = 0.0;
   out_5713559263870439236[282] = 0.0;
   out_5713559263870439236[283] = 0.0;
   out_5713559263870439236[284] = 0.0;
   out_5713559263870439236[285] = 1.0;
   out_5713559263870439236[286] = 0.0;
   out_5713559263870439236[287] = 0.0;
   out_5713559263870439236[288] = 0.0;
   out_5713559263870439236[289] = 0.0;
   out_5713559263870439236[290] = 0.0;
   out_5713559263870439236[291] = 0.0;
   out_5713559263870439236[292] = 0.0;
   out_5713559263870439236[293] = 0.0;
   out_5713559263870439236[294] = 0.0;
   out_5713559263870439236[295] = 0.0;
   out_5713559263870439236[296] = 0.0;
   out_5713559263870439236[297] = 0.0;
   out_5713559263870439236[298] = 0.0;
   out_5713559263870439236[299] = 0.0;
   out_5713559263870439236[300] = 0.0;
   out_5713559263870439236[301] = 0.0;
   out_5713559263870439236[302] = 0.0;
   out_5713559263870439236[303] = 0.0;
   out_5713559263870439236[304] = 1.0;
   out_5713559263870439236[305] = 0.0;
   out_5713559263870439236[306] = 0.0;
   out_5713559263870439236[307] = 0.0;
   out_5713559263870439236[308] = 0.0;
   out_5713559263870439236[309] = 0.0;
   out_5713559263870439236[310] = 0.0;
   out_5713559263870439236[311] = 0.0;
   out_5713559263870439236[312] = 0.0;
   out_5713559263870439236[313] = 0.0;
   out_5713559263870439236[314] = 0.0;
   out_5713559263870439236[315] = 0.0;
   out_5713559263870439236[316] = 0.0;
   out_5713559263870439236[317] = 0.0;
   out_5713559263870439236[318] = 0.0;
   out_5713559263870439236[319] = 0.0;
   out_5713559263870439236[320] = 0.0;
   out_5713559263870439236[321] = 0.0;
   out_5713559263870439236[322] = 0.0;
   out_5713559263870439236[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8630918301939408132) {
   out_8630918301939408132[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8630918301939408132[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8630918301939408132[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8630918301939408132[3] = dt*state[12] + state[3];
   out_8630918301939408132[4] = dt*state[13] + state[4];
   out_8630918301939408132[5] = dt*state[14] + state[5];
   out_8630918301939408132[6] = state[6];
   out_8630918301939408132[7] = state[7];
   out_8630918301939408132[8] = state[8];
   out_8630918301939408132[9] = state[9];
   out_8630918301939408132[10] = state[10];
   out_8630918301939408132[11] = state[11];
   out_8630918301939408132[12] = state[12];
   out_8630918301939408132[13] = state[13];
   out_8630918301939408132[14] = state[14];
   out_8630918301939408132[15] = state[15];
   out_8630918301939408132[16] = state[16];
   out_8630918301939408132[17] = state[17];
}
void F_fun(double *state, double dt, double *out_2793478971910559413) {
   out_2793478971910559413[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2793478971910559413[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2793478971910559413[2] = 0;
   out_2793478971910559413[3] = 0;
   out_2793478971910559413[4] = 0;
   out_2793478971910559413[5] = 0;
   out_2793478971910559413[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2793478971910559413[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2793478971910559413[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2793478971910559413[9] = 0;
   out_2793478971910559413[10] = 0;
   out_2793478971910559413[11] = 0;
   out_2793478971910559413[12] = 0;
   out_2793478971910559413[13] = 0;
   out_2793478971910559413[14] = 0;
   out_2793478971910559413[15] = 0;
   out_2793478971910559413[16] = 0;
   out_2793478971910559413[17] = 0;
   out_2793478971910559413[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2793478971910559413[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2793478971910559413[20] = 0;
   out_2793478971910559413[21] = 0;
   out_2793478971910559413[22] = 0;
   out_2793478971910559413[23] = 0;
   out_2793478971910559413[24] = 0;
   out_2793478971910559413[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2793478971910559413[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2793478971910559413[27] = 0;
   out_2793478971910559413[28] = 0;
   out_2793478971910559413[29] = 0;
   out_2793478971910559413[30] = 0;
   out_2793478971910559413[31] = 0;
   out_2793478971910559413[32] = 0;
   out_2793478971910559413[33] = 0;
   out_2793478971910559413[34] = 0;
   out_2793478971910559413[35] = 0;
   out_2793478971910559413[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2793478971910559413[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2793478971910559413[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2793478971910559413[39] = 0;
   out_2793478971910559413[40] = 0;
   out_2793478971910559413[41] = 0;
   out_2793478971910559413[42] = 0;
   out_2793478971910559413[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2793478971910559413[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2793478971910559413[45] = 0;
   out_2793478971910559413[46] = 0;
   out_2793478971910559413[47] = 0;
   out_2793478971910559413[48] = 0;
   out_2793478971910559413[49] = 0;
   out_2793478971910559413[50] = 0;
   out_2793478971910559413[51] = 0;
   out_2793478971910559413[52] = 0;
   out_2793478971910559413[53] = 0;
   out_2793478971910559413[54] = 0;
   out_2793478971910559413[55] = 0;
   out_2793478971910559413[56] = 0;
   out_2793478971910559413[57] = 1;
   out_2793478971910559413[58] = 0;
   out_2793478971910559413[59] = 0;
   out_2793478971910559413[60] = 0;
   out_2793478971910559413[61] = 0;
   out_2793478971910559413[62] = 0;
   out_2793478971910559413[63] = 0;
   out_2793478971910559413[64] = 0;
   out_2793478971910559413[65] = 0;
   out_2793478971910559413[66] = dt;
   out_2793478971910559413[67] = 0;
   out_2793478971910559413[68] = 0;
   out_2793478971910559413[69] = 0;
   out_2793478971910559413[70] = 0;
   out_2793478971910559413[71] = 0;
   out_2793478971910559413[72] = 0;
   out_2793478971910559413[73] = 0;
   out_2793478971910559413[74] = 0;
   out_2793478971910559413[75] = 0;
   out_2793478971910559413[76] = 1;
   out_2793478971910559413[77] = 0;
   out_2793478971910559413[78] = 0;
   out_2793478971910559413[79] = 0;
   out_2793478971910559413[80] = 0;
   out_2793478971910559413[81] = 0;
   out_2793478971910559413[82] = 0;
   out_2793478971910559413[83] = 0;
   out_2793478971910559413[84] = 0;
   out_2793478971910559413[85] = dt;
   out_2793478971910559413[86] = 0;
   out_2793478971910559413[87] = 0;
   out_2793478971910559413[88] = 0;
   out_2793478971910559413[89] = 0;
   out_2793478971910559413[90] = 0;
   out_2793478971910559413[91] = 0;
   out_2793478971910559413[92] = 0;
   out_2793478971910559413[93] = 0;
   out_2793478971910559413[94] = 0;
   out_2793478971910559413[95] = 1;
   out_2793478971910559413[96] = 0;
   out_2793478971910559413[97] = 0;
   out_2793478971910559413[98] = 0;
   out_2793478971910559413[99] = 0;
   out_2793478971910559413[100] = 0;
   out_2793478971910559413[101] = 0;
   out_2793478971910559413[102] = 0;
   out_2793478971910559413[103] = 0;
   out_2793478971910559413[104] = dt;
   out_2793478971910559413[105] = 0;
   out_2793478971910559413[106] = 0;
   out_2793478971910559413[107] = 0;
   out_2793478971910559413[108] = 0;
   out_2793478971910559413[109] = 0;
   out_2793478971910559413[110] = 0;
   out_2793478971910559413[111] = 0;
   out_2793478971910559413[112] = 0;
   out_2793478971910559413[113] = 0;
   out_2793478971910559413[114] = 1;
   out_2793478971910559413[115] = 0;
   out_2793478971910559413[116] = 0;
   out_2793478971910559413[117] = 0;
   out_2793478971910559413[118] = 0;
   out_2793478971910559413[119] = 0;
   out_2793478971910559413[120] = 0;
   out_2793478971910559413[121] = 0;
   out_2793478971910559413[122] = 0;
   out_2793478971910559413[123] = 0;
   out_2793478971910559413[124] = 0;
   out_2793478971910559413[125] = 0;
   out_2793478971910559413[126] = 0;
   out_2793478971910559413[127] = 0;
   out_2793478971910559413[128] = 0;
   out_2793478971910559413[129] = 0;
   out_2793478971910559413[130] = 0;
   out_2793478971910559413[131] = 0;
   out_2793478971910559413[132] = 0;
   out_2793478971910559413[133] = 1;
   out_2793478971910559413[134] = 0;
   out_2793478971910559413[135] = 0;
   out_2793478971910559413[136] = 0;
   out_2793478971910559413[137] = 0;
   out_2793478971910559413[138] = 0;
   out_2793478971910559413[139] = 0;
   out_2793478971910559413[140] = 0;
   out_2793478971910559413[141] = 0;
   out_2793478971910559413[142] = 0;
   out_2793478971910559413[143] = 0;
   out_2793478971910559413[144] = 0;
   out_2793478971910559413[145] = 0;
   out_2793478971910559413[146] = 0;
   out_2793478971910559413[147] = 0;
   out_2793478971910559413[148] = 0;
   out_2793478971910559413[149] = 0;
   out_2793478971910559413[150] = 0;
   out_2793478971910559413[151] = 0;
   out_2793478971910559413[152] = 1;
   out_2793478971910559413[153] = 0;
   out_2793478971910559413[154] = 0;
   out_2793478971910559413[155] = 0;
   out_2793478971910559413[156] = 0;
   out_2793478971910559413[157] = 0;
   out_2793478971910559413[158] = 0;
   out_2793478971910559413[159] = 0;
   out_2793478971910559413[160] = 0;
   out_2793478971910559413[161] = 0;
   out_2793478971910559413[162] = 0;
   out_2793478971910559413[163] = 0;
   out_2793478971910559413[164] = 0;
   out_2793478971910559413[165] = 0;
   out_2793478971910559413[166] = 0;
   out_2793478971910559413[167] = 0;
   out_2793478971910559413[168] = 0;
   out_2793478971910559413[169] = 0;
   out_2793478971910559413[170] = 0;
   out_2793478971910559413[171] = 1;
   out_2793478971910559413[172] = 0;
   out_2793478971910559413[173] = 0;
   out_2793478971910559413[174] = 0;
   out_2793478971910559413[175] = 0;
   out_2793478971910559413[176] = 0;
   out_2793478971910559413[177] = 0;
   out_2793478971910559413[178] = 0;
   out_2793478971910559413[179] = 0;
   out_2793478971910559413[180] = 0;
   out_2793478971910559413[181] = 0;
   out_2793478971910559413[182] = 0;
   out_2793478971910559413[183] = 0;
   out_2793478971910559413[184] = 0;
   out_2793478971910559413[185] = 0;
   out_2793478971910559413[186] = 0;
   out_2793478971910559413[187] = 0;
   out_2793478971910559413[188] = 0;
   out_2793478971910559413[189] = 0;
   out_2793478971910559413[190] = 1;
   out_2793478971910559413[191] = 0;
   out_2793478971910559413[192] = 0;
   out_2793478971910559413[193] = 0;
   out_2793478971910559413[194] = 0;
   out_2793478971910559413[195] = 0;
   out_2793478971910559413[196] = 0;
   out_2793478971910559413[197] = 0;
   out_2793478971910559413[198] = 0;
   out_2793478971910559413[199] = 0;
   out_2793478971910559413[200] = 0;
   out_2793478971910559413[201] = 0;
   out_2793478971910559413[202] = 0;
   out_2793478971910559413[203] = 0;
   out_2793478971910559413[204] = 0;
   out_2793478971910559413[205] = 0;
   out_2793478971910559413[206] = 0;
   out_2793478971910559413[207] = 0;
   out_2793478971910559413[208] = 0;
   out_2793478971910559413[209] = 1;
   out_2793478971910559413[210] = 0;
   out_2793478971910559413[211] = 0;
   out_2793478971910559413[212] = 0;
   out_2793478971910559413[213] = 0;
   out_2793478971910559413[214] = 0;
   out_2793478971910559413[215] = 0;
   out_2793478971910559413[216] = 0;
   out_2793478971910559413[217] = 0;
   out_2793478971910559413[218] = 0;
   out_2793478971910559413[219] = 0;
   out_2793478971910559413[220] = 0;
   out_2793478971910559413[221] = 0;
   out_2793478971910559413[222] = 0;
   out_2793478971910559413[223] = 0;
   out_2793478971910559413[224] = 0;
   out_2793478971910559413[225] = 0;
   out_2793478971910559413[226] = 0;
   out_2793478971910559413[227] = 0;
   out_2793478971910559413[228] = 1;
   out_2793478971910559413[229] = 0;
   out_2793478971910559413[230] = 0;
   out_2793478971910559413[231] = 0;
   out_2793478971910559413[232] = 0;
   out_2793478971910559413[233] = 0;
   out_2793478971910559413[234] = 0;
   out_2793478971910559413[235] = 0;
   out_2793478971910559413[236] = 0;
   out_2793478971910559413[237] = 0;
   out_2793478971910559413[238] = 0;
   out_2793478971910559413[239] = 0;
   out_2793478971910559413[240] = 0;
   out_2793478971910559413[241] = 0;
   out_2793478971910559413[242] = 0;
   out_2793478971910559413[243] = 0;
   out_2793478971910559413[244] = 0;
   out_2793478971910559413[245] = 0;
   out_2793478971910559413[246] = 0;
   out_2793478971910559413[247] = 1;
   out_2793478971910559413[248] = 0;
   out_2793478971910559413[249] = 0;
   out_2793478971910559413[250] = 0;
   out_2793478971910559413[251] = 0;
   out_2793478971910559413[252] = 0;
   out_2793478971910559413[253] = 0;
   out_2793478971910559413[254] = 0;
   out_2793478971910559413[255] = 0;
   out_2793478971910559413[256] = 0;
   out_2793478971910559413[257] = 0;
   out_2793478971910559413[258] = 0;
   out_2793478971910559413[259] = 0;
   out_2793478971910559413[260] = 0;
   out_2793478971910559413[261] = 0;
   out_2793478971910559413[262] = 0;
   out_2793478971910559413[263] = 0;
   out_2793478971910559413[264] = 0;
   out_2793478971910559413[265] = 0;
   out_2793478971910559413[266] = 1;
   out_2793478971910559413[267] = 0;
   out_2793478971910559413[268] = 0;
   out_2793478971910559413[269] = 0;
   out_2793478971910559413[270] = 0;
   out_2793478971910559413[271] = 0;
   out_2793478971910559413[272] = 0;
   out_2793478971910559413[273] = 0;
   out_2793478971910559413[274] = 0;
   out_2793478971910559413[275] = 0;
   out_2793478971910559413[276] = 0;
   out_2793478971910559413[277] = 0;
   out_2793478971910559413[278] = 0;
   out_2793478971910559413[279] = 0;
   out_2793478971910559413[280] = 0;
   out_2793478971910559413[281] = 0;
   out_2793478971910559413[282] = 0;
   out_2793478971910559413[283] = 0;
   out_2793478971910559413[284] = 0;
   out_2793478971910559413[285] = 1;
   out_2793478971910559413[286] = 0;
   out_2793478971910559413[287] = 0;
   out_2793478971910559413[288] = 0;
   out_2793478971910559413[289] = 0;
   out_2793478971910559413[290] = 0;
   out_2793478971910559413[291] = 0;
   out_2793478971910559413[292] = 0;
   out_2793478971910559413[293] = 0;
   out_2793478971910559413[294] = 0;
   out_2793478971910559413[295] = 0;
   out_2793478971910559413[296] = 0;
   out_2793478971910559413[297] = 0;
   out_2793478971910559413[298] = 0;
   out_2793478971910559413[299] = 0;
   out_2793478971910559413[300] = 0;
   out_2793478971910559413[301] = 0;
   out_2793478971910559413[302] = 0;
   out_2793478971910559413[303] = 0;
   out_2793478971910559413[304] = 1;
   out_2793478971910559413[305] = 0;
   out_2793478971910559413[306] = 0;
   out_2793478971910559413[307] = 0;
   out_2793478971910559413[308] = 0;
   out_2793478971910559413[309] = 0;
   out_2793478971910559413[310] = 0;
   out_2793478971910559413[311] = 0;
   out_2793478971910559413[312] = 0;
   out_2793478971910559413[313] = 0;
   out_2793478971910559413[314] = 0;
   out_2793478971910559413[315] = 0;
   out_2793478971910559413[316] = 0;
   out_2793478971910559413[317] = 0;
   out_2793478971910559413[318] = 0;
   out_2793478971910559413[319] = 0;
   out_2793478971910559413[320] = 0;
   out_2793478971910559413[321] = 0;
   out_2793478971910559413[322] = 0;
   out_2793478971910559413[323] = 1;
}
void h_4(double *state, double *unused, double *out_7989624062015171863) {
   out_7989624062015171863[0] = state[6] + state[9];
   out_7989624062015171863[1] = state[7] + state[10];
   out_7989624062015171863[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3893860537964142375) {
   out_3893860537964142375[0] = 0;
   out_3893860537964142375[1] = 0;
   out_3893860537964142375[2] = 0;
   out_3893860537964142375[3] = 0;
   out_3893860537964142375[4] = 0;
   out_3893860537964142375[5] = 0;
   out_3893860537964142375[6] = 1;
   out_3893860537964142375[7] = 0;
   out_3893860537964142375[8] = 0;
   out_3893860537964142375[9] = 1;
   out_3893860537964142375[10] = 0;
   out_3893860537964142375[11] = 0;
   out_3893860537964142375[12] = 0;
   out_3893860537964142375[13] = 0;
   out_3893860537964142375[14] = 0;
   out_3893860537964142375[15] = 0;
   out_3893860537964142375[16] = 0;
   out_3893860537964142375[17] = 0;
   out_3893860537964142375[18] = 0;
   out_3893860537964142375[19] = 0;
   out_3893860537964142375[20] = 0;
   out_3893860537964142375[21] = 0;
   out_3893860537964142375[22] = 0;
   out_3893860537964142375[23] = 0;
   out_3893860537964142375[24] = 0;
   out_3893860537964142375[25] = 1;
   out_3893860537964142375[26] = 0;
   out_3893860537964142375[27] = 0;
   out_3893860537964142375[28] = 1;
   out_3893860537964142375[29] = 0;
   out_3893860537964142375[30] = 0;
   out_3893860537964142375[31] = 0;
   out_3893860537964142375[32] = 0;
   out_3893860537964142375[33] = 0;
   out_3893860537964142375[34] = 0;
   out_3893860537964142375[35] = 0;
   out_3893860537964142375[36] = 0;
   out_3893860537964142375[37] = 0;
   out_3893860537964142375[38] = 0;
   out_3893860537964142375[39] = 0;
   out_3893860537964142375[40] = 0;
   out_3893860537964142375[41] = 0;
   out_3893860537964142375[42] = 0;
   out_3893860537964142375[43] = 0;
   out_3893860537964142375[44] = 1;
   out_3893860537964142375[45] = 0;
   out_3893860537964142375[46] = 0;
   out_3893860537964142375[47] = 1;
   out_3893860537964142375[48] = 0;
   out_3893860537964142375[49] = 0;
   out_3893860537964142375[50] = 0;
   out_3893860537964142375[51] = 0;
   out_3893860537964142375[52] = 0;
   out_3893860537964142375[53] = 0;
}
void h_10(double *state, double *unused, double *out_4661209692430104869) {
   out_4661209692430104869[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4661209692430104869[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4661209692430104869[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6313304956120644650) {
   out_6313304956120644650[0] = 0;
   out_6313304956120644650[1] = 9.8100000000000005*cos(state[1]);
   out_6313304956120644650[2] = 0;
   out_6313304956120644650[3] = 0;
   out_6313304956120644650[4] = -state[8];
   out_6313304956120644650[5] = state[7];
   out_6313304956120644650[6] = 0;
   out_6313304956120644650[7] = state[5];
   out_6313304956120644650[8] = -state[4];
   out_6313304956120644650[9] = 0;
   out_6313304956120644650[10] = 0;
   out_6313304956120644650[11] = 0;
   out_6313304956120644650[12] = 1;
   out_6313304956120644650[13] = 0;
   out_6313304956120644650[14] = 0;
   out_6313304956120644650[15] = 1;
   out_6313304956120644650[16] = 0;
   out_6313304956120644650[17] = 0;
   out_6313304956120644650[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6313304956120644650[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6313304956120644650[20] = 0;
   out_6313304956120644650[21] = state[8];
   out_6313304956120644650[22] = 0;
   out_6313304956120644650[23] = -state[6];
   out_6313304956120644650[24] = -state[5];
   out_6313304956120644650[25] = 0;
   out_6313304956120644650[26] = state[3];
   out_6313304956120644650[27] = 0;
   out_6313304956120644650[28] = 0;
   out_6313304956120644650[29] = 0;
   out_6313304956120644650[30] = 0;
   out_6313304956120644650[31] = 1;
   out_6313304956120644650[32] = 0;
   out_6313304956120644650[33] = 0;
   out_6313304956120644650[34] = 1;
   out_6313304956120644650[35] = 0;
   out_6313304956120644650[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6313304956120644650[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6313304956120644650[38] = 0;
   out_6313304956120644650[39] = -state[7];
   out_6313304956120644650[40] = state[6];
   out_6313304956120644650[41] = 0;
   out_6313304956120644650[42] = state[4];
   out_6313304956120644650[43] = -state[3];
   out_6313304956120644650[44] = 0;
   out_6313304956120644650[45] = 0;
   out_6313304956120644650[46] = 0;
   out_6313304956120644650[47] = 0;
   out_6313304956120644650[48] = 0;
   out_6313304956120644650[49] = 0;
   out_6313304956120644650[50] = 1;
   out_6313304956120644650[51] = 0;
   out_6313304956120644650[52] = 0;
   out_6313304956120644650[53] = 1;
}
void h_13(double *state, double *unused, double *out_4409203394174934042) {
   out_4409203394174934042[0] = state[3];
   out_4409203394174934042[1] = state[4];
   out_4409203394174934042[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7106134363296475176) {
   out_7106134363296475176[0] = 0;
   out_7106134363296475176[1] = 0;
   out_7106134363296475176[2] = 0;
   out_7106134363296475176[3] = 1;
   out_7106134363296475176[4] = 0;
   out_7106134363296475176[5] = 0;
   out_7106134363296475176[6] = 0;
   out_7106134363296475176[7] = 0;
   out_7106134363296475176[8] = 0;
   out_7106134363296475176[9] = 0;
   out_7106134363296475176[10] = 0;
   out_7106134363296475176[11] = 0;
   out_7106134363296475176[12] = 0;
   out_7106134363296475176[13] = 0;
   out_7106134363296475176[14] = 0;
   out_7106134363296475176[15] = 0;
   out_7106134363296475176[16] = 0;
   out_7106134363296475176[17] = 0;
   out_7106134363296475176[18] = 0;
   out_7106134363296475176[19] = 0;
   out_7106134363296475176[20] = 0;
   out_7106134363296475176[21] = 0;
   out_7106134363296475176[22] = 1;
   out_7106134363296475176[23] = 0;
   out_7106134363296475176[24] = 0;
   out_7106134363296475176[25] = 0;
   out_7106134363296475176[26] = 0;
   out_7106134363296475176[27] = 0;
   out_7106134363296475176[28] = 0;
   out_7106134363296475176[29] = 0;
   out_7106134363296475176[30] = 0;
   out_7106134363296475176[31] = 0;
   out_7106134363296475176[32] = 0;
   out_7106134363296475176[33] = 0;
   out_7106134363296475176[34] = 0;
   out_7106134363296475176[35] = 0;
   out_7106134363296475176[36] = 0;
   out_7106134363296475176[37] = 0;
   out_7106134363296475176[38] = 0;
   out_7106134363296475176[39] = 0;
   out_7106134363296475176[40] = 0;
   out_7106134363296475176[41] = 1;
   out_7106134363296475176[42] = 0;
   out_7106134363296475176[43] = 0;
   out_7106134363296475176[44] = 0;
   out_7106134363296475176[45] = 0;
   out_7106134363296475176[46] = 0;
   out_7106134363296475176[47] = 0;
   out_7106134363296475176[48] = 0;
   out_7106134363296475176[49] = 0;
   out_7106134363296475176[50] = 0;
   out_7106134363296475176[51] = 0;
   out_7106134363296475176[52] = 0;
   out_7106134363296475176[53] = 0;
}
void h_14(double *state, double *unused, double *out_8227357178803052208) {
   out_8227357178803052208[0] = state[6];
   out_8227357178803052208[1] = state[7];
   out_8227357178803052208[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7857101394303626904) {
   out_7857101394303626904[0] = 0;
   out_7857101394303626904[1] = 0;
   out_7857101394303626904[2] = 0;
   out_7857101394303626904[3] = 0;
   out_7857101394303626904[4] = 0;
   out_7857101394303626904[5] = 0;
   out_7857101394303626904[6] = 1;
   out_7857101394303626904[7] = 0;
   out_7857101394303626904[8] = 0;
   out_7857101394303626904[9] = 0;
   out_7857101394303626904[10] = 0;
   out_7857101394303626904[11] = 0;
   out_7857101394303626904[12] = 0;
   out_7857101394303626904[13] = 0;
   out_7857101394303626904[14] = 0;
   out_7857101394303626904[15] = 0;
   out_7857101394303626904[16] = 0;
   out_7857101394303626904[17] = 0;
   out_7857101394303626904[18] = 0;
   out_7857101394303626904[19] = 0;
   out_7857101394303626904[20] = 0;
   out_7857101394303626904[21] = 0;
   out_7857101394303626904[22] = 0;
   out_7857101394303626904[23] = 0;
   out_7857101394303626904[24] = 0;
   out_7857101394303626904[25] = 1;
   out_7857101394303626904[26] = 0;
   out_7857101394303626904[27] = 0;
   out_7857101394303626904[28] = 0;
   out_7857101394303626904[29] = 0;
   out_7857101394303626904[30] = 0;
   out_7857101394303626904[31] = 0;
   out_7857101394303626904[32] = 0;
   out_7857101394303626904[33] = 0;
   out_7857101394303626904[34] = 0;
   out_7857101394303626904[35] = 0;
   out_7857101394303626904[36] = 0;
   out_7857101394303626904[37] = 0;
   out_7857101394303626904[38] = 0;
   out_7857101394303626904[39] = 0;
   out_7857101394303626904[40] = 0;
   out_7857101394303626904[41] = 0;
   out_7857101394303626904[42] = 0;
   out_7857101394303626904[43] = 0;
   out_7857101394303626904[44] = 1;
   out_7857101394303626904[45] = 0;
   out_7857101394303626904[46] = 0;
   out_7857101394303626904[47] = 0;
   out_7857101394303626904[48] = 0;
   out_7857101394303626904[49] = 0;
   out_7857101394303626904[50] = 0;
   out_7857101394303626904[51] = 0;
   out_7857101394303626904[52] = 0;
   out_7857101394303626904[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_5153690809609871683) {
  err_fun(nom_x, delta_x, out_5153690809609871683);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5824035282483839647) {
  inv_err_fun(nom_x, true_x, out_5824035282483839647);
}
void pose_H_mod_fun(double *state, double *out_5713559263870439236) {
  H_mod_fun(state, out_5713559263870439236);
}
void pose_f_fun(double *state, double dt, double *out_8630918301939408132) {
  f_fun(state,  dt, out_8630918301939408132);
}
void pose_F_fun(double *state, double dt, double *out_2793478971910559413) {
  F_fun(state,  dt, out_2793478971910559413);
}
void pose_h_4(double *state, double *unused, double *out_7989624062015171863) {
  h_4(state, unused, out_7989624062015171863);
}
void pose_H_4(double *state, double *unused, double *out_3893860537964142375) {
  H_4(state, unused, out_3893860537964142375);
}
void pose_h_10(double *state, double *unused, double *out_4661209692430104869) {
  h_10(state, unused, out_4661209692430104869);
}
void pose_H_10(double *state, double *unused, double *out_6313304956120644650) {
  H_10(state, unused, out_6313304956120644650);
}
void pose_h_13(double *state, double *unused, double *out_4409203394174934042) {
  h_13(state, unused, out_4409203394174934042);
}
void pose_H_13(double *state, double *unused, double *out_7106134363296475176) {
  H_13(state, unused, out_7106134363296475176);
}
void pose_h_14(double *state, double *unused, double *out_8227357178803052208) {
  h_14(state, unused, out_8227357178803052208);
}
void pose_H_14(double *state, double *unused, double *out_7857101394303626904) {
  H_14(state, unused, out_7857101394303626904);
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
