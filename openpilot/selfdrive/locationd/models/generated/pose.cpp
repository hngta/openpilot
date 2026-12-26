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
void err_fun(double *nom_x, double *delta_x, double *out_1996718183967540431) {
   out_1996718183967540431[0] = delta_x[0] + nom_x[0];
   out_1996718183967540431[1] = delta_x[1] + nom_x[1];
   out_1996718183967540431[2] = delta_x[2] + nom_x[2];
   out_1996718183967540431[3] = delta_x[3] + nom_x[3];
   out_1996718183967540431[4] = delta_x[4] + nom_x[4];
   out_1996718183967540431[5] = delta_x[5] + nom_x[5];
   out_1996718183967540431[6] = delta_x[6] + nom_x[6];
   out_1996718183967540431[7] = delta_x[7] + nom_x[7];
   out_1996718183967540431[8] = delta_x[8] + nom_x[8];
   out_1996718183967540431[9] = delta_x[9] + nom_x[9];
   out_1996718183967540431[10] = delta_x[10] + nom_x[10];
   out_1996718183967540431[11] = delta_x[11] + nom_x[11];
   out_1996718183967540431[12] = delta_x[12] + nom_x[12];
   out_1996718183967540431[13] = delta_x[13] + nom_x[13];
   out_1996718183967540431[14] = delta_x[14] + nom_x[14];
   out_1996718183967540431[15] = delta_x[15] + nom_x[15];
   out_1996718183967540431[16] = delta_x[16] + nom_x[16];
   out_1996718183967540431[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6843553647071726862) {
   out_6843553647071726862[0] = -nom_x[0] + true_x[0];
   out_6843553647071726862[1] = -nom_x[1] + true_x[1];
   out_6843553647071726862[2] = -nom_x[2] + true_x[2];
   out_6843553647071726862[3] = -nom_x[3] + true_x[3];
   out_6843553647071726862[4] = -nom_x[4] + true_x[4];
   out_6843553647071726862[5] = -nom_x[5] + true_x[5];
   out_6843553647071726862[6] = -nom_x[6] + true_x[6];
   out_6843553647071726862[7] = -nom_x[7] + true_x[7];
   out_6843553647071726862[8] = -nom_x[8] + true_x[8];
   out_6843553647071726862[9] = -nom_x[9] + true_x[9];
   out_6843553647071726862[10] = -nom_x[10] + true_x[10];
   out_6843553647071726862[11] = -nom_x[11] + true_x[11];
   out_6843553647071726862[12] = -nom_x[12] + true_x[12];
   out_6843553647071726862[13] = -nom_x[13] + true_x[13];
   out_6843553647071726862[14] = -nom_x[14] + true_x[14];
   out_6843553647071726862[15] = -nom_x[15] + true_x[15];
   out_6843553647071726862[16] = -nom_x[16] + true_x[16];
   out_6843553647071726862[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8883627208181487982) {
   out_8883627208181487982[0] = 1.0;
   out_8883627208181487982[1] = 0.0;
   out_8883627208181487982[2] = 0.0;
   out_8883627208181487982[3] = 0.0;
   out_8883627208181487982[4] = 0.0;
   out_8883627208181487982[5] = 0.0;
   out_8883627208181487982[6] = 0.0;
   out_8883627208181487982[7] = 0.0;
   out_8883627208181487982[8] = 0.0;
   out_8883627208181487982[9] = 0.0;
   out_8883627208181487982[10] = 0.0;
   out_8883627208181487982[11] = 0.0;
   out_8883627208181487982[12] = 0.0;
   out_8883627208181487982[13] = 0.0;
   out_8883627208181487982[14] = 0.0;
   out_8883627208181487982[15] = 0.0;
   out_8883627208181487982[16] = 0.0;
   out_8883627208181487982[17] = 0.0;
   out_8883627208181487982[18] = 0.0;
   out_8883627208181487982[19] = 1.0;
   out_8883627208181487982[20] = 0.0;
   out_8883627208181487982[21] = 0.0;
   out_8883627208181487982[22] = 0.0;
   out_8883627208181487982[23] = 0.0;
   out_8883627208181487982[24] = 0.0;
   out_8883627208181487982[25] = 0.0;
   out_8883627208181487982[26] = 0.0;
   out_8883627208181487982[27] = 0.0;
   out_8883627208181487982[28] = 0.0;
   out_8883627208181487982[29] = 0.0;
   out_8883627208181487982[30] = 0.0;
   out_8883627208181487982[31] = 0.0;
   out_8883627208181487982[32] = 0.0;
   out_8883627208181487982[33] = 0.0;
   out_8883627208181487982[34] = 0.0;
   out_8883627208181487982[35] = 0.0;
   out_8883627208181487982[36] = 0.0;
   out_8883627208181487982[37] = 0.0;
   out_8883627208181487982[38] = 1.0;
   out_8883627208181487982[39] = 0.0;
   out_8883627208181487982[40] = 0.0;
   out_8883627208181487982[41] = 0.0;
   out_8883627208181487982[42] = 0.0;
   out_8883627208181487982[43] = 0.0;
   out_8883627208181487982[44] = 0.0;
   out_8883627208181487982[45] = 0.0;
   out_8883627208181487982[46] = 0.0;
   out_8883627208181487982[47] = 0.0;
   out_8883627208181487982[48] = 0.0;
   out_8883627208181487982[49] = 0.0;
   out_8883627208181487982[50] = 0.0;
   out_8883627208181487982[51] = 0.0;
   out_8883627208181487982[52] = 0.0;
   out_8883627208181487982[53] = 0.0;
   out_8883627208181487982[54] = 0.0;
   out_8883627208181487982[55] = 0.0;
   out_8883627208181487982[56] = 0.0;
   out_8883627208181487982[57] = 1.0;
   out_8883627208181487982[58] = 0.0;
   out_8883627208181487982[59] = 0.0;
   out_8883627208181487982[60] = 0.0;
   out_8883627208181487982[61] = 0.0;
   out_8883627208181487982[62] = 0.0;
   out_8883627208181487982[63] = 0.0;
   out_8883627208181487982[64] = 0.0;
   out_8883627208181487982[65] = 0.0;
   out_8883627208181487982[66] = 0.0;
   out_8883627208181487982[67] = 0.0;
   out_8883627208181487982[68] = 0.0;
   out_8883627208181487982[69] = 0.0;
   out_8883627208181487982[70] = 0.0;
   out_8883627208181487982[71] = 0.0;
   out_8883627208181487982[72] = 0.0;
   out_8883627208181487982[73] = 0.0;
   out_8883627208181487982[74] = 0.0;
   out_8883627208181487982[75] = 0.0;
   out_8883627208181487982[76] = 1.0;
   out_8883627208181487982[77] = 0.0;
   out_8883627208181487982[78] = 0.0;
   out_8883627208181487982[79] = 0.0;
   out_8883627208181487982[80] = 0.0;
   out_8883627208181487982[81] = 0.0;
   out_8883627208181487982[82] = 0.0;
   out_8883627208181487982[83] = 0.0;
   out_8883627208181487982[84] = 0.0;
   out_8883627208181487982[85] = 0.0;
   out_8883627208181487982[86] = 0.0;
   out_8883627208181487982[87] = 0.0;
   out_8883627208181487982[88] = 0.0;
   out_8883627208181487982[89] = 0.0;
   out_8883627208181487982[90] = 0.0;
   out_8883627208181487982[91] = 0.0;
   out_8883627208181487982[92] = 0.0;
   out_8883627208181487982[93] = 0.0;
   out_8883627208181487982[94] = 0.0;
   out_8883627208181487982[95] = 1.0;
   out_8883627208181487982[96] = 0.0;
   out_8883627208181487982[97] = 0.0;
   out_8883627208181487982[98] = 0.0;
   out_8883627208181487982[99] = 0.0;
   out_8883627208181487982[100] = 0.0;
   out_8883627208181487982[101] = 0.0;
   out_8883627208181487982[102] = 0.0;
   out_8883627208181487982[103] = 0.0;
   out_8883627208181487982[104] = 0.0;
   out_8883627208181487982[105] = 0.0;
   out_8883627208181487982[106] = 0.0;
   out_8883627208181487982[107] = 0.0;
   out_8883627208181487982[108] = 0.0;
   out_8883627208181487982[109] = 0.0;
   out_8883627208181487982[110] = 0.0;
   out_8883627208181487982[111] = 0.0;
   out_8883627208181487982[112] = 0.0;
   out_8883627208181487982[113] = 0.0;
   out_8883627208181487982[114] = 1.0;
   out_8883627208181487982[115] = 0.0;
   out_8883627208181487982[116] = 0.0;
   out_8883627208181487982[117] = 0.0;
   out_8883627208181487982[118] = 0.0;
   out_8883627208181487982[119] = 0.0;
   out_8883627208181487982[120] = 0.0;
   out_8883627208181487982[121] = 0.0;
   out_8883627208181487982[122] = 0.0;
   out_8883627208181487982[123] = 0.0;
   out_8883627208181487982[124] = 0.0;
   out_8883627208181487982[125] = 0.0;
   out_8883627208181487982[126] = 0.0;
   out_8883627208181487982[127] = 0.0;
   out_8883627208181487982[128] = 0.0;
   out_8883627208181487982[129] = 0.0;
   out_8883627208181487982[130] = 0.0;
   out_8883627208181487982[131] = 0.0;
   out_8883627208181487982[132] = 0.0;
   out_8883627208181487982[133] = 1.0;
   out_8883627208181487982[134] = 0.0;
   out_8883627208181487982[135] = 0.0;
   out_8883627208181487982[136] = 0.0;
   out_8883627208181487982[137] = 0.0;
   out_8883627208181487982[138] = 0.0;
   out_8883627208181487982[139] = 0.0;
   out_8883627208181487982[140] = 0.0;
   out_8883627208181487982[141] = 0.0;
   out_8883627208181487982[142] = 0.0;
   out_8883627208181487982[143] = 0.0;
   out_8883627208181487982[144] = 0.0;
   out_8883627208181487982[145] = 0.0;
   out_8883627208181487982[146] = 0.0;
   out_8883627208181487982[147] = 0.0;
   out_8883627208181487982[148] = 0.0;
   out_8883627208181487982[149] = 0.0;
   out_8883627208181487982[150] = 0.0;
   out_8883627208181487982[151] = 0.0;
   out_8883627208181487982[152] = 1.0;
   out_8883627208181487982[153] = 0.0;
   out_8883627208181487982[154] = 0.0;
   out_8883627208181487982[155] = 0.0;
   out_8883627208181487982[156] = 0.0;
   out_8883627208181487982[157] = 0.0;
   out_8883627208181487982[158] = 0.0;
   out_8883627208181487982[159] = 0.0;
   out_8883627208181487982[160] = 0.0;
   out_8883627208181487982[161] = 0.0;
   out_8883627208181487982[162] = 0.0;
   out_8883627208181487982[163] = 0.0;
   out_8883627208181487982[164] = 0.0;
   out_8883627208181487982[165] = 0.0;
   out_8883627208181487982[166] = 0.0;
   out_8883627208181487982[167] = 0.0;
   out_8883627208181487982[168] = 0.0;
   out_8883627208181487982[169] = 0.0;
   out_8883627208181487982[170] = 0.0;
   out_8883627208181487982[171] = 1.0;
   out_8883627208181487982[172] = 0.0;
   out_8883627208181487982[173] = 0.0;
   out_8883627208181487982[174] = 0.0;
   out_8883627208181487982[175] = 0.0;
   out_8883627208181487982[176] = 0.0;
   out_8883627208181487982[177] = 0.0;
   out_8883627208181487982[178] = 0.0;
   out_8883627208181487982[179] = 0.0;
   out_8883627208181487982[180] = 0.0;
   out_8883627208181487982[181] = 0.0;
   out_8883627208181487982[182] = 0.0;
   out_8883627208181487982[183] = 0.0;
   out_8883627208181487982[184] = 0.0;
   out_8883627208181487982[185] = 0.0;
   out_8883627208181487982[186] = 0.0;
   out_8883627208181487982[187] = 0.0;
   out_8883627208181487982[188] = 0.0;
   out_8883627208181487982[189] = 0.0;
   out_8883627208181487982[190] = 1.0;
   out_8883627208181487982[191] = 0.0;
   out_8883627208181487982[192] = 0.0;
   out_8883627208181487982[193] = 0.0;
   out_8883627208181487982[194] = 0.0;
   out_8883627208181487982[195] = 0.0;
   out_8883627208181487982[196] = 0.0;
   out_8883627208181487982[197] = 0.0;
   out_8883627208181487982[198] = 0.0;
   out_8883627208181487982[199] = 0.0;
   out_8883627208181487982[200] = 0.0;
   out_8883627208181487982[201] = 0.0;
   out_8883627208181487982[202] = 0.0;
   out_8883627208181487982[203] = 0.0;
   out_8883627208181487982[204] = 0.0;
   out_8883627208181487982[205] = 0.0;
   out_8883627208181487982[206] = 0.0;
   out_8883627208181487982[207] = 0.0;
   out_8883627208181487982[208] = 0.0;
   out_8883627208181487982[209] = 1.0;
   out_8883627208181487982[210] = 0.0;
   out_8883627208181487982[211] = 0.0;
   out_8883627208181487982[212] = 0.0;
   out_8883627208181487982[213] = 0.0;
   out_8883627208181487982[214] = 0.0;
   out_8883627208181487982[215] = 0.0;
   out_8883627208181487982[216] = 0.0;
   out_8883627208181487982[217] = 0.0;
   out_8883627208181487982[218] = 0.0;
   out_8883627208181487982[219] = 0.0;
   out_8883627208181487982[220] = 0.0;
   out_8883627208181487982[221] = 0.0;
   out_8883627208181487982[222] = 0.0;
   out_8883627208181487982[223] = 0.0;
   out_8883627208181487982[224] = 0.0;
   out_8883627208181487982[225] = 0.0;
   out_8883627208181487982[226] = 0.0;
   out_8883627208181487982[227] = 0.0;
   out_8883627208181487982[228] = 1.0;
   out_8883627208181487982[229] = 0.0;
   out_8883627208181487982[230] = 0.0;
   out_8883627208181487982[231] = 0.0;
   out_8883627208181487982[232] = 0.0;
   out_8883627208181487982[233] = 0.0;
   out_8883627208181487982[234] = 0.0;
   out_8883627208181487982[235] = 0.0;
   out_8883627208181487982[236] = 0.0;
   out_8883627208181487982[237] = 0.0;
   out_8883627208181487982[238] = 0.0;
   out_8883627208181487982[239] = 0.0;
   out_8883627208181487982[240] = 0.0;
   out_8883627208181487982[241] = 0.0;
   out_8883627208181487982[242] = 0.0;
   out_8883627208181487982[243] = 0.0;
   out_8883627208181487982[244] = 0.0;
   out_8883627208181487982[245] = 0.0;
   out_8883627208181487982[246] = 0.0;
   out_8883627208181487982[247] = 1.0;
   out_8883627208181487982[248] = 0.0;
   out_8883627208181487982[249] = 0.0;
   out_8883627208181487982[250] = 0.0;
   out_8883627208181487982[251] = 0.0;
   out_8883627208181487982[252] = 0.0;
   out_8883627208181487982[253] = 0.0;
   out_8883627208181487982[254] = 0.0;
   out_8883627208181487982[255] = 0.0;
   out_8883627208181487982[256] = 0.0;
   out_8883627208181487982[257] = 0.0;
   out_8883627208181487982[258] = 0.0;
   out_8883627208181487982[259] = 0.0;
   out_8883627208181487982[260] = 0.0;
   out_8883627208181487982[261] = 0.0;
   out_8883627208181487982[262] = 0.0;
   out_8883627208181487982[263] = 0.0;
   out_8883627208181487982[264] = 0.0;
   out_8883627208181487982[265] = 0.0;
   out_8883627208181487982[266] = 1.0;
   out_8883627208181487982[267] = 0.0;
   out_8883627208181487982[268] = 0.0;
   out_8883627208181487982[269] = 0.0;
   out_8883627208181487982[270] = 0.0;
   out_8883627208181487982[271] = 0.0;
   out_8883627208181487982[272] = 0.0;
   out_8883627208181487982[273] = 0.0;
   out_8883627208181487982[274] = 0.0;
   out_8883627208181487982[275] = 0.0;
   out_8883627208181487982[276] = 0.0;
   out_8883627208181487982[277] = 0.0;
   out_8883627208181487982[278] = 0.0;
   out_8883627208181487982[279] = 0.0;
   out_8883627208181487982[280] = 0.0;
   out_8883627208181487982[281] = 0.0;
   out_8883627208181487982[282] = 0.0;
   out_8883627208181487982[283] = 0.0;
   out_8883627208181487982[284] = 0.0;
   out_8883627208181487982[285] = 1.0;
   out_8883627208181487982[286] = 0.0;
   out_8883627208181487982[287] = 0.0;
   out_8883627208181487982[288] = 0.0;
   out_8883627208181487982[289] = 0.0;
   out_8883627208181487982[290] = 0.0;
   out_8883627208181487982[291] = 0.0;
   out_8883627208181487982[292] = 0.0;
   out_8883627208181487982[293] = 0.0;
   out_8883627208181487982[294] = 0.0;
   out_8883627208181487982[295] = 0.0;
   out_8883627208181487982[296] = 0.0;
   out_8883627208181487982[297] = 0.0;
   out_8883627208181487982[298] = 0.0;
   out_8883627208181487982[299] = 0.0;
   out_8883627208181487982[300] = 0.0;
   out_8883627208181487982[301] = 0.0;
   out_8883627208181487982[302] = 0.0;
   out_8883627208181487982[303] = 0.0;
   out_8883627208181487982[304] = 1.0;
   out_8883627208181487982[305] = 0.0;
   out_8883627208181487982[306] = 0.0;
   out_8883627208181487982[307] = 0.0;
   out_8883627208181487982[308] = 0.0;
   out_8883627208181487982[309] = 0.0;
   out_8883627208181487982[310] = 0.0;
   out_8883627208181487982[311] = 0.0;
   out_8883627208181487982[312] = 0.0;
   out_8883627208181487982[313] = 0.0;
   out_8883627208181487982[314] = 0.0;
   out_8883627208181487982[315] = 0.0;
   out_8883627208181487982[316] = 0.0;
   out_8883627208181487982[317] = 0.0;
   out_8883627208181487982[318] = 0.0;
   out_8883627208181487982[319] = 0.0;
   out_8883627208181487982[320] = 0.0;
   out_8883627208181487982[321] = 0.0;
   out_8883627208181487982[322] = 0.0;
   out_8883627208181487982[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8645189525676232011) {
   out_8645189525676232011[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8645189525676232011[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8645189525676232011[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8645189525676232011[3] = dt*state[12] + state[3];
   out_8645189525676232011[4] = dt*state[13] + state[4];
   out_8645189525676232011[5] = dt*state[14] + state[5];
   out_8645189525676232011[6] = state[6];
   out_8645189525676232011[7] = state[7];
   out_8645189525676232011[8] = state[8];
   out_8645189525676232011[9] = state[9];
   out_8645189525676232011[10] = state[10];
   out_8645189525676232011[11] = state[11];
   out_8645189525676232011[12] = state[12];
   out_8645189525676232011[13] = state[13];
   out_8645189525676232011[14] = state[14];
   out_8645189525676232011[15] = state[15];
   out_8645189525676232011[16] = state[16];
   out_8645189525676232011[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4943305046667919471) {
   out_4943305046667919471[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4943305046667919471[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4943305046667919471[2] = 0;
   out_4943305046667919471[3] = 0;
   out_4943305046667919471[4] = 0;
   out_4943305046667919471[5] = 0;
   out_4943305046667919471[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4943305046667919471[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4943305046667919471[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4943305046667919471[9] = 0;
   out_4943305046667919471[10] = 0;
   out_4943305046667919471[11] = 0;
   out_4943305046667919471[12] = 0;
   out_4943305046667919471[13] = 0;
   out_4943305046667919471[14] = 0;
   out_4943305046667919471[15] = 0;
   out_4943305046667919471[16] = 0;
   out_4943305046667919471[17] = 0;
   out_4943305046667919471[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4943305046667919471[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4943305046667919471[20] = 0;
   out_4943305046667919471[21] = 0;
   out_4943305046667919471[22] = 0;
   out_4943305046667919471[23] = 0;
   out_4943305046667919471[24] = 0;
   out_4943305046667919471[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4943305046667919471[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4943305046667919471[27] = 0;
   out_4943305046667919471[28] = 0;
   out_4943305046667919471[29] = 0;
   out_4943305046667919471[30] = 0;
   out_4943305046667919471[31] = 0;
   out_4943305046667919471[32] = 0;
   out_4943305046667919471[33] = 0;
   out_4943305046667919471[34] = 0;
   out_4943305046667919471[35] = 0;
   out_4943305046667919471[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4943305046667919471[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4943305046667919471[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4943305046667919471[39] = 0;
   out_4943305046667919471[40] = 0;
   out_4943305046667919471[41] = 0;
   out_4943305046667919471[42] = 0;
   out_4943305046667919471[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4943305046667919471[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4943305046667919471[45] = 0;
   out_4943305046667919471[46] = 0;
   out_4943305046667919471[47] = 0;
   out_4943305046667919471[48] = 0;
   out_4943305046667919471[49] = 0;
   out_4943305046667919471[50] = 0;
   out_4943305046667919471[51] = 0;
   out_4943305046667919471[52] = 0;
   out_4943305046667919471[53] = 0;
   out_4943305046667919471[54] = 0;
   out_4943305046667919471[55] = 0;
   out_4943305046667919471[56] = 0;
   out_4943305046667919471[57] = 1;
   out_4943305046667919471[58] = 0;
   out_4943305046667919471[59] = 0;
   out_4943305046667919471[60] = 0;
   out_4943305046667919471[61] = 0;
   out_4943305046667919471[62] = 0;
   out_4943305046667919471[63] = 0;
   out_4943305046667919471[64] = 0;
   out_4943305046667919471[65] = 0;
   out_4943305046667919471[66] = dt;
   out_4943305046667919471[67] = 0;
   out_4943305046667919471[68] = 0;
   out_4943305046667919471[69] = 0;
   out_4943305046667919471[70] = 0;
   out_4943305046667919471[71] = 0;
   out_4943305046667919471[72] = 0;
   out_4943305046667919471[73] = 0;
   out_4943305046667919471[74] = 0;
   out_4943305046667919471[75] = 0;
   out_4943305046667919471[76] = 1;
   out_4943305046667919471[77] = 0;
   out_4943305046667919471[78] = 0;
   out_4943305046667919471[79] = 0;
   out_4943305046667919471[80] = 0;
   out_4943305046667919471[81] = 0;
   out_4943305046667919471[82] = 0;
   out_4943305046667919471[83] = 0;
   out_4943305046667919471[84] = 0;
   out_4943305046667919471[85] = dt;
   out_4943305046667919471[86] = 0;
   out_4943305046667919471[87] = 0;
   out_4943305046667919471[88] = 0;
   out_4943305046667919471[89] = 0;
   out_4943305046667919471[90] = 0;
   out_4943305046667919471[91] = 0;
   out_4943305046667919471[92] = 0;
   out_4943305046667919471[93] = 0;
   out_4943305046667919471[94] = 0;
   out_4943305046667919471[95] = 1;
   out_4943305046667919471[96] = 0;
   out_4943305046667919471[97] = 0;
   out_4943305046667919471[98] = 0;
   out_4943305046667919471[99] = 0;
   out_4943305046667919471[100] = 0;
   out_4943305046667919471[101] = 0;
   out_4943305046667919471[102] = 0;
   out_4943305046667919471[103] = 0;
   out_4943305046667919471[104] = dt;
   out_4943305046667919471[105] = 0;
   out_4943305046667919471[106] = 0;
   out_4943305046667919471[107] = 0;
   out_4943305046667919471[108] = 0;
   out_4943305046667919471[109] = 0;
   out_4943305046667919471[110] = 0;
   out_4943305046667919471[111] = 0;
   out_4943305046667919471[112] = 0;
   out_4943305046667919471[113] = 0;
   out_4943305046667919471[114] = 1;
   out_4943305046667919471[115] = 0;
   out_4943305046667919471[116] = 0;
   out_4943305046667919471[117] = 0;
   out_4943305046667919471[118] = 0;
   out_4943305046667919471[119] = 0;
   out_4943305046667919471[120] = 0;
   out_4943305046667919471[121] = 0;
   out_4943305046667919471[122] = 0;
   out_4943305046667919471[123] = 0;
   out_4943305046667919471[124] = 0;
   out_4943305046667919471[125] = 0;
   out_4943305046667919471[126] = 0;
   out_4943305046667919471[127] = 0;
   out_4943305046667919471[128] = 0;
   out_4943305046667919471[129] = 0;
   out_4943305046667919471[130] = 0;
   out_4943305046667919471[131] = 0;
   out_4943305046667919471[132] = 0;
   out_4943305046667919471[133] = 1;
   out_4943305046667919471[134] = 0;
   out_4943305046667919471[135] = 0;
   out_4943305046667919471[136] = 0;
   out_4943305046667919471[137] = 0;
   out_4943305046667919471[138] = 0;
   out_4943305046667919471[139] = 0;
   out_4943305046667919471[140] = 0;
   out_4943305046667919471[141] = 0;
   out_4943305046667919471[142] = 0;
   out_4943305046667919471[143] = 0;
   out_4943305046667919471[144] = 0;
   out_4943305046667919471[145] = 0;
   out_4943305046667919471[146] = 0;
   out_4943305046667919471[147] = 0;
   out_4943305046667919471[148] = 0;
   out_4943305046667919471[149] = 0;
   out_4943305046667919471[150] = 0;
   out_4943305046667919471[151] = 0;
   out_4943305046667919471[152] = 1;
   out_4943305046667919471[153] = 0;
   out_4943305046667919471[154] = 0;
   out_4943305046667919471[155] = 0;
   out_4943305046667919471[156] = 0;
   out_4943305046667919471[157] = 0;
   out_4943305046667919471[158] = 0;
   out_4943305046667919471[159] = 0;
   out_4943305046667919471[160] = 0;
   out_4943305046667919471[161] = 0;
   out_4943305046667919471[162] = 0;
   out_4943305046667919471[163] = 0;
   out_4943305046667919471[164] = 0;
   out_4943305046667919471[165] = 0;
   out_4943305046667919471[166] = 0;
   out_4943305046667919471[167] = 0;
   out_4943305046667919471[168] = 0;
   out_4943305046667919471[169] = 0;
   out_4943305046667919471[170] = 0;
   out_4943305046667919471[171] = 1;
   out_4943305046667919471[172] = 0;
   out_4943305046667919471[173] = 0;
   out_4943305046667919471[174] = 0;
   out_4943305046667919471[175] = 0;
   out_4943305046667919471[176] = 0;
   out_4943305046667919471[177] = 0;
   out_4943305046667919471[178] = 0;
   out_4943305046667919471[179] = 0;
   out_4943305046667919471[180] = 0;
   out_4943305046667919471[181] = 0;
   out_4943305046667919471[182] = 0;
   out_4943305046667919471[183] = 0;
   out_4943305046667919471[184] = 0;
   out_4943305046667919471[185] = 0;
   out_4943305046667919471[186] = 0;
   out_4943305046667919471[187] = 0;
   out_4943305046667919471[188] = 0;
   out_4943305046667919471[189] = 0;
   out_4943305046667919471[190] = 1;
   out_4943305046667919471[191] = 0;
   out_4943305046667919471[192] = 0;
   out_4943305046667919471[193] = 0;
   out_4943305046667919471[194] = 0;
   out_4943305046667919471[195] = 0;
   out_4943305046667919471[196] = 0;
   out_4943305046667919471[197] = 0;
   out_4943305046667919471[198] = 0;
   out_4943305046667919471[199] = 0;
   out_4943305046667919471[200] = 0;
   out_4943305046667919471[201] = 0;
   out_4943305046667919471[202] = 0;
   out_4943305046667919471[203] = 0;
   out_4943305046667919471[204] = 0;
   out_4943305046667919471[205] = 0;
   out_4943305046667919471[206] = 0;
   out_4943305046667919471[207] = 0;
   out_4943305046667919471[208] = 0;
   out_4943305046667919471[209] = 1;
   out_4943305046667919471[210] = 0;
   out_4943305046667919471[211] = 0;
   out_4943305046667919471[212] = 0;
   out_4943305046667919471[213] = 0;
   out_4943305046667919471[214] = 0;
   out_4943305046667919471[215] = 0;
   out_4943305046667919471[216] = 0;
   out_4943305046667919471[217] = 0;
   out_4943305046667919471[218] = 0;
   out_4943305046667919471[219] = 0;
   out_4943305046667919471[220] = 0;
   out_4943305046667919471[221] = 0;
   out_4943305046667919471[222] = 0;
   out_4943305046667919471[223] = 0;
   out_4943305046667919471[224] = 0;
   out_4943305046667919471[225] = 0;
   out_4943305046667919471[226] = 0;
   out_4943305046667919471[227] = 0;
   out_4943305046667919471[228] = 1;
   out_4943305046667919471[229] = 0;
   out_4943305046667919471[230] = 0;
   out_4943305046667919471[231] = 0;
   out_4943305046667919471[232] = 0;
   out_4943305046667919471[233] = 0;
   out_4943305046667919471[234] = 0;
   out_4943305046667919471[235] = 0;
   out_4943305046667919471[236] = 0;
   out_4943305046667919471[237] = 0;
   out_4943305046667919471[238] = 0;
   out_4943305046667919471[239] = 0;
   out_4943305046667919471[240] = 0;
   out_4943305046667919471[241] = 0;
   out_4943305046667919471[242] = 0;
   out_4943305046667919471[243] = 0;
   out_4943305046667919471[244] = 0;
   out_4943305046667919471[245] = 0;
   out_4943305046667919471[246] = 0;
   out_4943305046667919471[247] = 1;
   out_4943305046667919471[248] = 0;
   out_4943305046667919471[249] = 0;
   out_4943305046667919471[250] = 0;
   out_4943305046667919471[251] = 0;
   out_4943305046667919471[252] = 0;
   out_4943305046667919471[253] = 0;
   out_4943305046667919471[254] = 0;
   out_4943305046667919471[255] = 0;
   out_4943305046667919471[256] = 0;
   out_4943305046667919471[257] = 0;
   out_4943305046667919471[258] = 0;
   out_4943305046667919471[259] = 0;
   out_4943305046667919471[260] = 0;
   out_4943305046667919471[261] = 0;
   out_4943305046667919471[262] = 0;
   out_4943305046667919471[263] = 0;
   out_4943305046667919471[264] = 0;
   out_4943305046667919471[265] = 0;
   out_4943305046667919471[266] = 1;
   out_4943305046667919471[267] = 0;
   out_4943305046667919471[268] = 0;
   out_4943305046667919471[269] = 0;
   out_4943305046667919471[270] = 0;
   out_4943305046667919471[271] = 0;
   out_4943305046667919471[272] = 0;
   out_4943305046667919471[273] = 0;
   out_4943305046667919471[274] = 0;
   out_4943305046667919471[275] = 0;
   out_4943305046667919471[276] = 0;
   out_4943305046667919471[277] = 0;
   out_4943305046667919471[278] = 0;
   out_4943305046667919471[279] = 0;
   out_4943305046667919471[280] = 0;
   out_4943305046667919471[281] = 0;
   out_4943305046667919471[282] = 0;
   out_4943305046667919471[283] = 0;
   out_4943305046667919471[284] = 0;
   out_4943305046667919471[285] = 1;
   out_4943305046667919471[286] = 0;
   out_4943305046667919471[287] = 0;
   out_4943305046667919471[288] = 0;
   out_4943305046667919471[289] = 0;
   out_4943305046667919471[290] = 0;
   out_4943305046667919471[291] = 0;
   out_4943305046667919471[292] = 0;
   out_4943305046667919471[293] = 0;
   out_4943305046667919471[294] = 0;
   out_4943305046667919471[295] = 0;
   out_4943305046667919471[296] = 0;
   out_4943305046667919471[297] = 0;
   out_4943305046667919471[298] = 0;
   out_4943305046667919471[299] = 0;
   out_4943305046667919471[300] = 0;
   out_4943305046667919471[301] = 0;
   out_4943305046667919471[302] = 0;
   out_4943305046667919471[303] = 0;
   out_4943305046667919471[304] = 1;
   out_4943305046667919471[305] = 0;
   out_4943305046667919471[306] = 0;
   out_4943305046667919471[307] = 0;
   out_4943305046667919471[308] = 0;
   out_4943305046667919471[309] = 0;
   out_4943305046667919471[310] = 0;
   out_4943305046667919471[311] = 0;
   out_4943305046667919471[312] = 0;
   out_4943305046667919471[313] = 0;
   out_4943305046667919471[314] = 0;
   out_4943305046667919471[315] = 0;
   out_4943305046667919471[316] = 0;
   out_4943305046667919471[317] = 0;
   out_4943305046667919471[318] = 0;
   out_4943305046667919471[319] = 0;
   out_4943305046667919471[320] = 0;
   out_4943305046667919471[321] = 0;
   out_4943305046667919471[322] = 0;
   out_4943305046667919471[323] = 1;
}
void h_4(double *state, double *unused, double *out_3415036993362941279) {
   out_3415036993362941279[0] = state[6] + state[9];
   out_3415036993362941279[1] = state[7] + state[10];
   out_3415036993362941279[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3035545401429529261) {
   out_3035545401429529261[0] = 0;
   out_3035545401429529261[1] = 0;
   out_3035545401429529261[2] = 0;
   out_3035545401429529261[3] = 0;
   out_3035545401429529261[4] = 0;
   out_3035545401429529261[5] = 0;
   out_3035545401429529261[6] = 1;
   out_3035545401429529261[7] = 0;
   out_3035545401429529261[8] = 0;
   out_3035545401429529261[9] = 1;
   out_3035545401429529261[10] = 0;
   out_3035545401429529261[11] = 0;
   out_3035545401429529261[12] = 0;
   out_3035545401429529261[13] = 0;
   out_3035545401429529261[14] = 0;
   out_3035545401429529261[15] = 0;
   out_3035545401429529261[16] = 0;
   out_3035545401429529261[17] = 0;
   out_3035545401429529261[18] = 0;
   out_3035545401429529261[19] = 0;
   out_3035545401429529261[20] = 0;
   out_3035545401429529261[21] = 0;
   out_3035545401429529261[22] = 0;
   out_3035545401429529261[23] = 0;
   out_3035545401429529261[24] = 0;
   out_3035545401429529261[25] = 1;
   out_3035545401429529261[26] = 0;
   out_3035545401429529261[27] = 0;
   out_3035545401429529261[28] = 1;
   out_3035545401429529261[29] = 0;
   out_3035545401429529261[30] = 0;
   out_3035545401429529261[31] = 0;
   out_3035545401429529261[32] = 0;
   out_3035545401429529261[33] = 0;
   out_3035545401429529261[34] = 0;
   out_3035545401429529261[35] = 0;
   out_3035545401429529261[36] = 0;
   out_3035545401429529261[37] = 0;
   out_3035545401429529261[38] = 0;
   out_3035545401429529261[39] = 0;
   out_3035545401429529261[40] = 0;
   out_3035545401429529261[41] = 0;
   out_3035545401429529261[42] = 0;
   out_3035545401429529261[43] = 0;
   out_3035545401429529261[44] = 1;
   out_3035545401429529261[45] = 0;
   out_3035545401429529261[46] = 0;
   out_3035545401429529261[47] = 1;
   out_3035545401429529261[48] = 0;
   out_3035545401429529261[49] = 0;
   out_3035545401429529261[50] = 0;
   out_3035545401429529261[51] = 0;
   out_3035545401429529261[52] = 0;
   out_3035545401429529261[53] = 0;
}
void h_10(double *state, double *unused, double *out_7545270040049755478) {
   out_7545270040049755478[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7545270040049755478[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7545270040049755478[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_9029873541249175537) {
   out_9029873541249175537[0] = 0;
   out_9029873541249175537[1] = 9.8100000000000005*cos(state[1]);
   out_9029873541249175537[2] = 0;
   out_9029873541249175537[3] = 0;
   out_9029873541249175537[4] = -state[8];
   out_9029873541249175537[5] = state[7];
   out_9029873541249175537[6] = 0;
   out_9029873541249175537[7] = state[5];
   out_9029873541249175537[8] = -state[4];
   out_9029873541249175537[9] = 0;
   out_9029873541249175537[10] = 0;
   out_9029873541249175537[11] = 0;
   out_9029873541249175537[12] = 1;
   out_9029873541249175537[13] = 0;
   out_9029873541249175537[14] = 0;
   out_9029873541249175537[15] = 1;
   out_9029873541249175537[16] = 0;
   out_9029873541249175537[17] = 0;
   out_9029873541249175537[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_9029873541249175537[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_9029873541249175537[20] = 0;
   out_9029873541249175537[21] = state[8];
   out_9029873541249175537[22] = 0;
   out_9029873541249175537[23] = -state[6];
   out_9029873541249175537[24] = -state[5];
   out_9029873541249175537[25] = 0;
   out_9029873541249175537[26] = state[3];
   out_9029873541249175537[27] = 0;
   out_9029873541249175537[28] = 0;
   out_9029873541249175537[29] = 0;
   out_9029873541249175537[30] = 0;
   out_9029873541249175537[31] = 1;
   out_9029873541249175537[32] = 0;
   out_9029873541249175537[33] = 0;
   out_9029873541249175537[34] = 1;
   out_9029873541249175537[35] = 0;
   out_9029873541249175537[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_9029873541249175537[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_9029873541249175537[38] = 0;
   out_9029873541249175537[39] = -state[7];
   out_9029873541249175537[40] = state[6];
   out_9029873541249175537[41] = 0;
   out_9029873541249175537[42] = state[4];
   out_9029873541249175537[43] = -state[3];
   out_9029873541249175537[44] = 0;
   out_9029873541249175537[45] = 0;
   out_9029873541249175537[46] = 0;
   out_9029873541249175537[47] = 0;
   out_9029873541249175537[48] = 0;
   out_9029873541249175537[49] = 0;
   out_9029873541249175537[50] = 1;
   out_9029873541249175537[51] = 0;
   out_9029873541249175537[52] = 0;
   out_9029873541249175537[53] = 1;
}
void h_13(double *state, double *unused, double *out_3515450043240781297) {
   out_3515450043240781297[0] = state[3];
   out_3515450043240781297[1] = state[4];
   out_3515450043240781297[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6247819226761862062) {
   out_6247819226761862062[0] = 0;
   out_6247819226761862062[1] = 0;
   out_6247819226761862062[2] = 0;
   out_6247819226761862062[3] = 1;
   out_6247819226761862062[4] = 0;
   out_6247819226761862062[5] = 0;
   out_6247819226761862062[6] = 0;
   out_6247819226761862062[7] = 0;
   out_6247819226761862062[8] = 0;
   out_6247819226761862062[9] = 0;
   out_6247819226761862062[10] = 0;
   out_6247819226761862062[11] = 0;
   out_6247819226761862062[12] = 0;
   out_6247819226761862062[13] = 0;
   out_6247819226761862062[14] = 0;
   out_6247819226761862062[15] = 0;
   out_6247819226761862062[16] = 0;
   out_6247819226761862062[17] = 0;
   out_6247819226761862062[18] = 0;
   out_6247819226761862062[19] = 0;
   out_6247819226761862062[20] = 0;
   out_6247819226761862062[21] = 0;
   out_6247819226761862062[22] = 1;
   out_6247819226761862062[23] = 0;
   out_6247819226761862062[24] = 0;
   out_6247819226761862062[25] = 0;
   out_6247819226761862062[26] = 0;
   out_6247819226761862062[27] = 0;
   out_6247819226761862062[28] = 0;
   out_6247819226761862062[29] = 0;
   out_6247819226761862062[30] = 0;
   out_6247819226761862062[31] = 0;
   out_6247819226761862062[32] = 0;
   out_6247819226761862062[33] = 0;
   out_6247819226761862062[34] = 0;
   out_6247819226761862062[35] = 0;
   out_6247819226761862062[36] = 0;
   out_6247819226761862062[37] = 0;
   out_6247819226761862062[38] = 0;
   out_6247819226761862062[39] = 0;
   out_6247819226761862062[40] = 0;
   out_6247819226761862062[41] = 1;
   out_6247819226761862062[42] = 0;
   out_6247819226761862062[43] = 0;
   out_6247819226761862062[44] = 0;
   out_6247819226761862062[45] = 0;
   out_6247819226761862062[46] = 0;
   out_6247819226761862062[47] = 0;
   out_6247819226761862062[48] = 0;
   out_6247819226761862062[49] = 0;
   out_6247819226761862062[50] = 0;
   out_6247819226761862062[51] = 0;
   out_6247819226761862062[52] = 0;
   out_6247819226761862062[53] = 0;
}
void h_14(double *state, double *unused, double *out_4636929634776046219) {
   out_4636929634776046219[0] = state[6];
   out_4636929634776046219[1] = state[7];
   out_4636929634776046219[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6998786257769013790) {
   out_6998786257769013790[0] = 0;
   out_6998786257769013790[1] = 0;
   out_6998786257769013790[2] = 0;
   out_6998786257769013790[3] = 0;
   out_6998786257769013790[4] = 0;
   out_6998786257769013790[5] = 0;
   out_6998786257769013790[6] = 1;
   out_6998786257769013790[7] = 0;
   out_6998786257769013790[8] = 0;
   out_6998786257769013790[9] = 0;
   out_6998786257769013790[10] = 0;
   out_6998786257769013790[11] = 0;
   out_6998786257769013790[12] = 0;
   out_6998786257769013790[13] = 0;
   out_6998786257769013790[14] = 0;
   out_6998786257769013790[15] = 0;
   out_6998786257769013790[16] = 0;
   out_6998786257769013790[17] = 0;
   out_6998786257769013790[18] = 0;
   out_6998786257769013790[19] = 0;
   out_6998786257769013790[20] = 0;
   out_6998786257769013790[21] = 0;
   out_6998786257769013790[22] = 0;
   out_6998786257769013790[23] = 0;
   out_6998786257769013790[24] = 0;
   out_6998786257769013790[25] = 1;
   out_6998786257769013790[26] = 0;
   out_6998786257769013790[27] = 0;
   out_6998786257769013790[28] = 0;
   out_6998786257769013790[29] = 0;
   out_6998786257769013790[30] = 0;
   out_6998786257769013790[31] = 0;
   out_6998786257769013790[32] = 0;
   out_6998786257769013790[33] = 0;
   out_6998786257769013790[34] = 0;
   out_6998786257769013790[35] = 0;
   out_6998786257769013790[36] = 0;
   out_6998786257769013790[37] = 0;
   out_6998786257769013790[38] = 0;
   out_6998786257769013790[39] = 0;
   out_6998786257769013790[40] = 0;
   out_6998786257769013790[41] = 0;
   out_6998786257769013790[42] = 0;
   out_6998786257769013790[43] = 0;
   out_6998786257769013790[44] = 1;
   out_6998786257769013790[45] = 0;
   out_6998786257769013790[46] = 0;
   out_6998786257769013790[47] = 0;
   out_6998786257769013790[48] = 0;
   out_6998786257769013790[49] = 0;
   out_6998786257769013790[50] = 0;
   out_6998786257769013790[51] = 0;
   out_6998786257769013790[52] = 0;
   out_6998786257769013790[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_1996718183967540431) {
  err_fun(nom_x, delta_x, out_1996718183967540431);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6843553647071726862) {
  inv_err_fun(nom_x, true_x, out_6843553647071726862);
}
void pose_H_mod_fun(double *state, double *out_8883627208181487982) {
  H_mod_fun(state, out_8883627208181487982);
}
void pose_f_fun(double *state, double dt, double *out_8645189525676232011) {
  f_fun(state,  dt, out_8645189525676232011);
}
void pose_F_fun(double *state, double dt, double *out_4943305046667919471) {
  F_fun(state,  dt, out_4943305046667919471);
}
void pose_h_4(double *state, double *unused, double *out_3415036993362941279) {
  h_4(state, unused, out_3415036993362941279);
}
void pose_H_4(double *state, double *unused, double *out_3035545401429529261) {
  H_4(state, unused, out_3035545401429529261);
}
void pose_h_10(double *state, double *unused, double *out_7545270040049755478) {
  h_10(state, unused, out_7545270040049755478);
}
void pose_H_10(double *state, double *unused, double *out_9029873541249175537) {
  H_10(state, unused, out_9029873541249175537);
}
void pose_h_13(double *state, double *unused, double *out_3515450043240781297) {
  h_13(state, unused, out_3515450043240781297);
}
void pose_H_13(double *state, double *unused, double *out_6247819226761862062) {
  H_13(state, unused, out_6247819226761862062);
}
void pose_h_14(double *state, double *unused, double *out_4636929634776046219) {
  h_14(state, unused, out_4636929634776046219);
}
void pose_H_14(double *state, double *unused, double *out_6998786257769013790) {
  H_14(state, unused, out_6998786257769013790);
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
