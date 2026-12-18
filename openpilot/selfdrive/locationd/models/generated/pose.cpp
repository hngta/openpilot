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
void err_fun(double *nom_x, double *delta_x, double *out_9164584407942509216) {
   out_9164584407942509216[0] = delta_x[0] + nom_x[0];
   out_9164584407942509216[1] = delta_x[1] + nom_x[1];
   out_9164584407942509216[2] = delta_x[2] + nom_x[2];
   out_9164584407942509216[3] = delta_x[3] + nom_x[3];
   out_9164584407942509216[4] = delta_x[4] + nom_x[4];
   out_9164584407942509216[5] = delta_x[5] + nom_x[5];
   out_9164584407942509216[6] = delta_x[6] + nom_x[6];
   out_9164584407942509216[7] = delta_x[7] + nom_x[7];
   out_9164584407942509216[8] = delta_x[8] + nom_x[8];
   out_9164584407942509216[9] = delta_x[9] + nom_x[9];
   out_9164584407942509216[10] = delta_x[10] + nom_x[10];
   out_9164584407942509216[11] = delta_x[11] + nom_x[11];
   out_9164584407942509216[12] = delta_x[12] + nom_x[12];
   out_9164584407942509216[13] = delta_x[13] + nom_x[13];
   out_9164584407942509216[14] = delta_x[14] + nom_x[14];
   out_9164584407942509216[15] = delta_x[15] + nom_x[15];
   out_9164584407942509216[16] = delta_x[16] + nom_x[16];
   out_9164584407942509216[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7337181499264463942) {
   out_7337181499264463942[0] = -nom_x[0] + true_x[0];
   out_7337181499264463942[1] = -nom_x[1] + true_x[1];
   out_7337181499264463942[2] = -nom_x[2] + true_x[2];
   out_7337181499264463942[3] = -nom_x[3] + true_x[3];
   out_7337181499264463942[4] = -nom_x[4] + true_x[4];
   out_7337181499264463942[5] = -nom_x[5] + true_x[5];
   out_7337181499264463942[6] = -nom_x[6] + true_x[6];
   out_7337181499264463942[7] = -nom_x[7] + true_x[7];
   out_7337181499264463942[8] = -nom_x[8] + true_x[8];
   out_7337181499264463942[9] = -nom_x[9] + true_x[9];
   out_7337181499264463942[10] = -nom_x[10] + true_x[10];
   out_7337181499264463942[11] = -nom_x[11] + true_x[11];
   out_7337181499264463942[12] = -nom_x[12] + true_x[12];
   out_7337181499264463942[13] = -nom_x[13] + true_x[13];
   out_7337181499264463942[14] = -nom_x[14] + true_x[14];
   out_7337181499264463942[15] = -nom_x[15] + true_x[15];
   out_7337181499264463942[16] = -nom_x[16] + true_x[16];
   out_7337181499264463942[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3224594848989829956) {
   out_3224594848989829956[0] = 1.0;
   out_3224594848989829956[1] = 0.0;
   out_3224594848989829956[2] = 0.0;
   out_3224594848989829956[3] = 0.0;
   out_3224594848989829956[4] = 0.0;
   out_3224594848989829956[5] = 0.0;
   out_3224594848989829956[6] = 0.0;
   out_3224594848989829956[7] = 0.0;
   out_3224594848989829956[8] = 0.0;
   out_3224594848989829956[9] = 0.0;
   out_3224594848989829956[10] = 0.0;
   out_3224594848989829956[11] = 0.0;
   out_3224594848989829956[12] = 0.0;
   out_3224594848989829956[13] = 0.0;
   out_3224594848989829956[14] = 0.0;
   out_3224594848989829956[15] = 0.0;
   out_3224594848989829956[16] = 0.0;
   out_3224594848989829956[17] = 0.0;
   out_3224594848989829956[18] = 0.0;
   out_3224594848989829956[19] = 1.0;
   out_3224594848989829956[20] = 0.0;
   out_3224594848989829956[21] = 0.0;
   out_3224594848989829956[22] = 0.0;
   out_3224594848989829956[23] = 0.0;
   out_3224594848989829956[24] = 0.0;
   out_3224594848989829956[25] = 0.0;
   out_3224594848989829956[26] = 0.0;
   out_3224594848989829956[27] = 0.0;
   out_3224594848989829956[28] = 0.0;
   out_3224594848989829956[29] = 0.0;
   out_3224594848989829956[30] = 0.0;
   out_3224594848989829956[31] = 0.0;
   out_3224594848989829956[32] = 0.0;
   out_3224594848989829956[33] = 0.0;
   out_3224594848989829956[34] = 0.0;
   out_3224594848989829956[35] = 0.0;
   out_3224594848989829956[36] = 0.0;
   out_3224594848989829956[37] = 0.0;
   out_3224594848989829956[38] = 1.0;
   out_3224594848989829956[39] = 0.0;
   out_3224594848989829956[40] = 0.0;
   out_3224594848989829956[41] = 0.0;
   out_3224594848989829956[42] = 0.0;
   out_3224594848989829956[43] = 0.0;
   out_3224594848989829956[44] = 0.0;
   out_3224594848989829956[45] = 0.0;
   out_3224594848989829956[46] = 0.0;
   out_3224594848989829956[47] = 0.0;
   out_3224594848989829956[48] = 0.0;
   out_3224594848989829956[49] = 0.0;
   out_3224594848989829956[50] = 0.0;
   out_3224594848989829956[51] = 0.0;
   out_3224594848989829956[52] = 0.0;
   out_3224594848989829956[53] = 0.0;
   out_3224594848989829956[54] = 0.0;
   out_3224594848989829956[55] = 0.0;
   out_3224594848989829956[56] = 0.0;
   out_3224594848989829956[57] = 1.0;
   out_3224594848989829956[58] = 0.0;
   out_3224594848989829956[59] = 0.0;
   out_3224594848989829956[60] = 0.0;
   out_3224594848989829956[61] = 0.0;
   out_3224594848989829956[62] = 0.0;
   out_3224594848989829956[63] = 0.0;
   out_3224594848989829956[64] = 0.0;
   out_3224594848989829956[65] = 0.0;
   out_3224594848989829956[66] = 0.0;
   out_3224594848989829956[67] = 0.0;
   out_3224594848989829956[68] = 0.0;
   out_3224594848989829956[69] = 0.0;
   out_3224594848989829956[70] = 0.0;
   out_3224594848989829956[71] = 0.0;
   out_3224594848989829956[72] = 0.0;
   out_3224594848989829956[73] = 0.0;
   out_3224594848989829956[74] = 0.0;
   out_3224594848989829956[75] = 0.0;
   out_3224594848989829956[76] = 1.0;
   out_3224594848989829956[77] = 0.0;
   out_3224594848989829956[78] = 0.0;
   out_3224594848989829956[79] = 0.0;
   out_3224594848989829956[80] = 0.0;
   out_3224594848989829956[81] = 0.0;
   out_3224594848989829956[82] = 0.0;
   out_3224594848989829956[83] = 0.0;
   out_3224594848989829956[84] = 0.0;
   out_3224594848989829956[85] = 0.0;
   out_3224594848989829956[86] = 0.0;
   out_3224594848989829956[87] = 0.0;
   out_3224594848989829956[88] = 0.0;
   out_3224594848989829956[89] = 0.0;
   out_3224594848989829956[90] = 0.0;
   out_3224594848989829956[91] = 0.0;
   out_3224594848989829956[92] = 0.0;
   out_3224594848989829956[93] = 0.0;
   out_3224594848989829956[94] = 0.0;
   out_3224594848989829956[95] = 1.0;
   out_3224594848989829956[96] = 0.0;
   out_3224594848989829956[97] = 0.0;
   out_3224594848989829956[98] = 0.0;
   out_3224594848989829956[99] = 0.0;
   out_3224594848989829956[100] = 0.0;
   out_3224594848989829956[101] = 0.0;
   out_3224594848989829956[102] = 0.0;
   out_3224594848989829956[103] = 0.0;
   out_3224594848989829956[104] = 0.0;
   out_3224594848989829956[105] = 0.0;
   out_3224594848989829956[106] = 0.0;
   out_3224594848989829956[107] = 0.0;
   out_3224594848989829956[108] = 0.0;
   out_3224594848989829956[109] = 0.0;
   out_3224594848989829956[110] = 0.0;
   out_3224594848989829956[111] = 0.0;
   out_3224594848989829956[112] = 0.0;
   out_3224594848989829956[113] = 0.0;
   out_3224594848989829956[114] = 1.0;
   out_3224594848989829956[115] = 0.0;
   out_3224594848989829956[116] = 0.0;
   out_3224594848989829956[117] = 0.0;
   out_3224594848989829956[118] = 0.0;
   out_3224594848989829956[119] = 0.0;
   out_3224594848989829956[120] = 0.0;
   out_3224594848989829956[121] = 0.0;
   out_3224594848989829956[122] = 0.0;
   out_3224594848989829956[123] = 0.0;
   out_3224594848989829956[124] = 0.0;
   out_3224594848989829956[125] = 0.0;
   out_3224594848989829956[126] = 0.0;
   out_3224594848989829956[127] = 0.0;
   out_3224594848989829956[128] = 0.0;
   out_3224594848989829956[129] = 0.0;
   out_3224594848989829956[130] = 0.0;
   out_3224594848989829956[131] = 0.0;
   out_3224594848989829956[132] = 0.0;
   out_3224594848989829956[133] = 1.0;
   out_3224594848989829956[134] = 0.0;
   out_3224594848989829956[135] = 0.0;
   out_3224594848989829956[136] = 0.0;
   out_3224594848989829956[137] = 0.0;
   out_3224594848989829956[138] = 0.0;
   out_3224594848989829956[139] = 0.0;
   out_3224594848989829956[140] = 0.0;
   out_3224594848989829956[141] = 0.0;
   out_3224594848989829956[142] = 0.0;
   out_3224594848989829956[143] = 0.0;
   out_3224594848989829956[144] = 0.0;
   out_3224594848989829956[145] = 0.0;
   out_3224594848989829956[146] = 0.0;
   out_3224594848989829956[147] = 0.0;
   out_3224594848989829956[148] = 0.0;
   out_3224594848989829956[149] = 0.0;
   out_3224594848989829956[150] = 0.0;
   out_3224594848989829956[151] = 0.0;
   out_3224594848989829956[152] = 1.0;
   out_3224594848989829956[153] = 0.0;
   out_3224594848989829956[154] = 0.0;
   out_3224594848989829956[155] = 0.0;
   out_3224594848989829956[156] = 0.0;
   out_3224594848989829956[157] = 0.0;
   out_3224594848989829956[158] = 0.0;
   out_3224594848989829956[159] = 0.0;
   out_3224594848989829956[160] = 0.0;
   out_3224594848989829956[161] = 0.0;
   out_3224594848989829956[162] = 0.0;
   out_3224594848989829956[163] = 0.0;
   out_3224594848989829956[164] = 0.0;
   out_3224594848989829956[165] = 0.0;
   out_3224594848989829956[166] = 0.0;
   out_3224594848989829956[167] = 0.0;
   out_3224594848989829956[168] = 0.0;
   out_3224594848989829956[169] = 0.0;
   out_3224594848989829956[170] = 0.0;
   out_3224594848989829956[171] = 1.0;
   out_3224594848989829956[172] = 0.0;
   out_3224594848989829956[173] = 0.0;
   out_3224594848989829956[174] = 0.0;
   out_3224594848989829956[175] = 0.0;
   out_3224594848989829956[176] = 0.0;
   out_3224594848989829956[177] = 0.0;
   out_3224594848989829956[178] = 0.0;
   out_3224594848989829956[179] = 0.0;
   out_3224594848989829956[180] = 0.0;
   out_3224594848989829956[181] = 0.0;
   out_3224594848989829956[182] = 0.0;
   out_3224594848989829956[183] = 0.0;
   out_3224594848989829956[184] = 0.0;
   out_3224594848989829956[185] = 0.0;
   out_3224594848989829956[186] = 0.0;
   out_3224594848989829956[187] = 0.0;
   out_3224594848989829956[188] = 0.0;
   out_3224594848989829956[189] = 0.0;
   out_3224594848989829956[190] = 1.0;
   out_3224594848989829956[191] = 0.0;
   out_3224594848989829956[192] = 0.0;
   out_3224594848989829956[193] = 0.0;
   out_3224594848989829956[194] = 0.0;
   out_3224594848989829956[195] = 0.0;
   out_3224594848989829956[196] = 0.0;
   out_3224594848989829956[197] = 0.0;
   out_3224594848989829956[198] = 0.0;
   out_3224594848989829956[199] = 0.0;
   out_3224594848989829956[200] = 0.0;
   out_3224594848989829956[201] = 0.0;
   out_3224594848989829956[202] = 0.0;
   out_3224594848989829956[203] = 0.0;
   out_3224594848989829956[204] = 0.0;
   out_3224594848989829956[205] = 0.0;
   out_3224594848989829956[206] = 0.0;
   out_3224594848989829956[207] = 0.0;
   out_3224594848989829956[208] = 0.0;
   out_3224594848989829956[209] = 1.0;
   out_3224594848989829956[210] = 0.0;
   out_3224594848989829956[211] = 0.0;
   out_3224594848989829956[212] = 0.0;
   out_3224594848989829956[213] = 0.0;
   out_3224594848989829956[214] = 0.0;
   out_3224594848989829956[215] = 0.0;
   out_3224594848989829956[216] = 0.0;
   out_3224594848989829956[217] = 0.0;
   out_3224594848989829956[218] = 0.0;
   out_3224594848989829956[219] = 0.0;
   out_3224594848989829956[220] = 0.0;
   out_3224594848989829956[221] = 0.0;
   out_3224594848989829956[222] = 0.0;
   out_3224594848989829956[223] = 0.0;
   out_3224594848989829956[224] = 0.0;
   out_3224594848989829956[225] = 0.0;
   out_3224594848989829956[226] = 0.0;
   out_3224594848989829956[227] = 0.0;
   out_3224594848989829956[228] = 1.0;
   out_3224594848989829956[229] = 0.0;
   out_3224594848989829956[230] = 0.0;
   out_3224594848989829956[231] = 0.0;
   out_3224594848989829956[232] = 0.0;
   out_3224594848989829956[233] = 0.0;
   out_3224594848989829956[234] = 0.0;
   out_3224594848989829956[235] = 0.0;
   out_3224594848989829956[236] = 0.0;
   out_3224594848989829956[237] = 0.0;
   out_3224594848989829956[238] = 0.0;
   out_3224594848989829956[239] = 0.0;
   out_3224594848989829956[240] = 0.0;
   out_3224594848989829956[241] = 0.0;
   out_3224594848989829956[242] = 0.0;
   out_3224594848989829956[243] = 0.0;
   out_3224594848989829956[244] = 0.0;
   out_3224594848989829956[245] = 0.0;
   out_3224594848989829956[246] = 0.0;
   out_3224594848989829956[247] = 1.0;
   out_3224594848989829956[248] = 0.0;
   out_3224594848989829956[249] = 0.0;
   out_3224594848989829956[250] = 0.0;
   out_3224594848989829956[251] = 0.0;
   out_3224594848989829956[252] = 0.0;
   out_3224594848989829956[253] = 0.0;
   out_3224594848989829956[254] = 0.0;
   out_3224594848989829956[255] = 0.0;
   out_3224594848989829956[256] = 0.0;
   out_3224594848989829956[257] = 0.0;
   out_3224594848989829956[258] = 0.0;
   out_3224594848989829956[259] = 0.0;
   out_3224594848989829956[260] = 0.0;
   out_3224594848989829956[261] = 0.0;
   out_3224594848989829956[262] = 0.0;
   out_3224594848989829956[263] = 0.0;
   out_3224594848989829956[264] = 0.0;
   out_3224594848989829956[265] = 0.0;
   out_3224594848989829956[266] = 1.0;
   out_3224594848989829956[267] = 0.0;
   out_3224594848989829956[268] = 0.0;
   out_3224594848989829956[269] = 0.0;
   out_3224594848989829956[270] = 0.0;
   out_3224594848989829956[271] = 0.0;
   out_3224594848989829956[272] = 0.0;
   out_3224594848989829956[273] = 0.0;
   out_3224594848989829956[274] = 0.0;
   out_3224594848989829956[275] = 0.0;
   out_3224594848989829956[276] = 0.0;
   out_3224594848989829956[277] = 0.0;
   out_3224594848989829956[278] = 0.0;
   out_3224594848989829956[279] = 0.0;
   out_3224594848989829956[280] = 0.0;
   out_3224594848989829956[281] = 0.0;
   out_3224594848989829956[282] = 0.0;
   out_3224594848989829956[283] = 0.0;
   out_3224594848989829956[284] = 0.0;
   out_3224594848989829956[285] = 1.0;
   out_3224594848989829956[286] = 0.0;
   out_3224594848989829956[287] = 0.0;
   out_3224594848989829956[288] = 0.0;
   out_3224594848989829956[289] = 0.0;
   out_3224594848989829956[290] = 0.0;
   out_3224594848989829956[291] = 0.0;
   out_3224594848989829956[292] = 0.0;
   out_3224594848989829956[293] = 0.0;
   out_3224594848989829956[294] = 0.0;
   out_3224594848989829956[295] = 0.0;
   out_3224594848989829956[296] = 0.0;
   out_3224594848989829956[297] = 0.0;
   out_3224594848989829956[298] = 0.0;
   out_3224594848989829956[299] = 0.0;
   out_3224594848989829956[300] = 0.0;
   out_3224594848989829956[301] = 0.0;
   out_3224594848989829956[302] = 0.0;
   out_3224594848989829956[303] = 0.0;
   out_3224594848989829956[304] = 1.0;
   out_3224594848989829956[305] = 0.0;
   out_3224594848989829956[306] = 0.0;
   out_3224594848989829956[307] = 0.0;
   out_3224594848989829956[308] = 0.0;
   out_3224594848989829956[309] = 0.0;
   out_3224594848989829956[310] = 0.0;
   out_3224594848989829956[311] = 0.0;
   out_3224594848989829956[312] = 0.0;
   out_3224594848989829956[313] = 0.0;
   out_3224594848989829956[314] = 0.0;
   out_3224594848989829956[315] = 0.0;
   out_3224594848989829956[316] = 0.0;
   out_3224594848989829956[317] = 0.0;
   out_3224594848989829956[318] = 0.0;
   out_3224594848989829956[319] = 0.0;
   out_3224594848989829956[320] = 0.0;
   out_3224594848989829956[321] = 0.0;
   out_3224594848989829956[322] = 0.0;
   out_3224594848989829956[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8557916847491380894) {
   out_8557916847491380894[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8557916847491380894[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8557916847491380894[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8557916847491380894[3] = dt*state[12] + state[3];
   out_8557916847491380894[4] = dt*state[13] + state[4];
   out_8557916847491380894[5] = dt*state[14] + state[5];
   out_8557916847491380894[6] = state[6];
   out_8557916847491380894[7] = state[7];
   out_8557916847491380894[8] = state[8];
   out_8557916847491380894[9] = state[9];
   out_8557916847491380894[10] = state[10];
   out_8557916847491380894[11] = state[11];
   out_8557916847491380894[12] = state[12];
   out_8557916847491380894[13] = state[13];
   out_8557916847491380894[14] = state[14];
   out_8557916847491380894[15] = state[15];
   out_8557916847491380894[16] = state[16];
   out_8557916847491380894[17] = state[17];
}
void F_fun(double *state, double dt, double *out_8642760846044671690) {
   out_8642760846044671690[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8642760846044671690[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8642760846044671690[2] = 0;
   out_8642760846044671690[3] = 0;
   out_8642760846044671690[4] = 0;
   out_8642760846044671690[5] = 0;
   out_8642760846044671690[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8642760846044671690[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8642760846044671690[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8642760846044671690[9] = 0;
   out_8642760846044671690[10] = 0;
   out_8642760846044671690[11] = 0;
   out_8642760846044671690[12] = 0;
   out_8642760846044671690[13] = 0;
   out_8642760846044671690[14] = 0;
   out_8642760846044671690[15] = 0;
   out_8642760846044671690[16] = 0;
   out_8642760846044671690[17] = 0;
   out_8642760846044671690[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8642760846044671690[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8642760846044671690[20] = 0;
   out_8642760846044671690[21] = 0;
   out_8642760846044671690[22] = 0;
   out_8642760846044671690[23] = 0;
   out_8642760846044671690[24] = 0;
   out_8642760846044671690[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8642760846044671690[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8642760846044671690[27] = 0;
   out_8642760846044671690[28] = 0;
   out_8642760846044671690[29] = 0;
   out_8642760846044671690[30] = 0;
   out_8642760846044671690[31] = 0;
   out_8642760846044671690[32] = 0;
   out_8642760846044671690[33] = 0;
   out_8642760846044671690[34] = 0;
   out_8642760846044671690[35] = 0;
   out_8642760846044671690[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8642760846044671690[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8642760846044671690[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8642760846044671690[39] = 0;
   out_8642760846044671690[40] = 0;
   out_8642760846044671690[41] = 0;
   out_8642760846044671690[42] = 0;
   out_8642760846044671690[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8642760846044671690[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8642760846044671690[45] = 0;
   out_8642760846044671690[46] = 0;
   out_8642760846044671690[47] = 0;
   out_8642760846044671690[48] = 0;
   out_8642760846044671690[49] = 0;
   out_8642760846044671690[50] = 0;
   out_8642760846044671690[51] = 0;
   out_8642760846044671690[52] = 0;
   out_8642760846044671690[53] = 0;
   out_8642760846044671690[54] = 0;
   out_8642760846044671690[55] = 0;
   out_8642760846044671690[56] = 0;
   out_8642760846044671690[57] = 1;
   out_8642760846044671690[58] = 0;
   out_8642760846044671690[59] = 0;
   out_8642760846044671690[60] = 0;
   out_8642760846044671690[61] = 0;
   out_8642760846044671690[62] = 0;
   out_8642760846044671690[63] = 0;
   out_8642760846044671690[64] = 0;
   out_8642760846044671690[65] = 0;
   out_8642760846044671690[66] = dt;
   out_8642760846044671690[67] = 0;
   out_8642760846044671690[68] = 0;
   out_8642760846044671690[69] = 0;
   out_8642760846044671690[70] = 0;
   out_8642760846044671690[71] = 0;
   out_8642760846044671690[72] = 0;
   out_8642760846044671690[73] = 0;
   out_8642760846044671690[74] = 0;
   out_8642760846044671690[75] = 0;
   out_8642760846044671690[76] = 1;
   out_8642760846044671690[77] = 0;
   out_8642760846044671690[78] = 0;
   out_8642760846044671690[79] = 0;
   out_8642760846044671690[80] = 0;
   out_8642760846044671690[81] = 0;
   out_8642760846044671690[82] = 0;
   out_8642760846044671690[83] = 0;
   out_8642760846044671690[84] = 0;
   out_8642760846044671690[85] = dt;
   out_8642760846044671690[86] = 0;
   out_8642760846044671690[87] = 0;
   out_8642760846044671690[88] = 0;
   out_8642760846044671690[89] = 0;
   out_8642760846044671690[90] = 0;
   out_8642760846044671690[91] = 0;
   out_8642760846044671690[92] = 0;
   out_8642760846044671690[93] = 0;
   out_8642760846044671690[94] = 0;
   out_8642760846044671690[95] = 1;
   out_8642760846044671690[96] = 0;
   out_8642760846044671690[97] = 0;
   out_8642760846044671690[98] = 0;
   out_8642760846044671690[99] = 0;
   out_8642760846044671690[100] = 0;
   out_8642760846044671690[101] = 0;
   out_8642760846044671690[102] = 0;
   out_8642760846044671690[103] = 0;
   out_8642760846044671690[104] = dt;
   out_8642760846044671690[105] = 0;
   out_8642760846044671690[106] = 0;
   out_8642760846044671690[107] = 0;
   out_8642760846044671690[108] = 0;
   out_8642760846044671690[109] = 0;
   out_8642760846044671690[110] = 0;
   out_8642760846044671690[111] = 0;
   out_8642760846044671690[112] = 0;
   out_8642760846044671690[113] = 0;
   out_8642760846044671690[114] = 1;
   out_8642760846044671690[115] = 0;
   out_8642760846044671690[116] = 0;
   out_8642760846044671690[117] = 0;
   out_8642760846044671690[118] = 0;
   out_8642760846044671690[119] = 0;
   out_8642760846044671690[120] = 0;
   out_8642760846044671690[121] = 0;
   out_8642760846044671690[122] = 0;
   out_8642760846044671690[123] = 0;
   out_8642760846044671690[124] = 0;
   out_8642760846044671690[125] = 0;
   out_8642760846044671690[126] = 0;
   out_8642760846044671690[127] = 0;
   out_8642760846044671690[128] = 0;
   out_8642760846044671690[129] = 0;
   out_8642760846044671690[130] = 0;
   out_8642760846044671690[131] = 0;
   out_8642760846044671690[132] = 0;
   out_8642760846044671690[133] = 1;
   out_8642760846044671690[134] = 0;
   out_8642760846044671690[135] = 0;
   out_8642760846044671690[136] = 0;
   out_8642760846044671690[137] = 0;
   out_8642760846044671690[138] = 0;
   out_8642760846044671690[139] = 0;
   out_8642760846044671690[140] = 0;
   out_8642760846044671690[141] = 0;
   out_8642760846044671690[142] = 0;
   out_8642760846044671690[143] = 0;
   out_8642760846044671690[144] = 0;
   out_8642760846044671690[145] = 0;
   out_8642760846044671690[146] = 0;
   out_8642760846044671690[147] = 0;
   out_8642760846044671690[148] = 0;
   out_8642760846044671690[149] = 0;
   out_8642760846044671690[150] = 0;
   out_8642760846044671690[151] = 0;
   out_8642760846044671690[152] = 1;
   out_8642760846044671690[153] = 0;
   out_8642760846044671690[154] = 0;
   out_8642760846044671690[155] = 0;
   out_8642760846044671690[156] = 0;
   out_8642760846044671690[157] = 0;
   out_8642760846044671690[158] = 0;
   out_8642760846044671690[159] = 0;
   out_8642760846044671690[160] = 0;
   out_8642760846044671690[161] = 0;
   out_8642760846044671690[162] = 0;
   out_8642760846044671690[163] = 0;
   out_8642760846044671690[164] = 0;
   out_8642760846044671690[165] = 0;
   out_8642760846044671690[166] = 0;
   out_8642760846044671690[167] = 0;
   out_8642760846044671690[168] = 0;
   out_8642760846044671690[169] = 0;
   out_8642760846044671690[170] = 0;
   out_8642760846044671690[171] = 1;
   out_8642760846044671690[172] = 0;
   out_8642760846044671690[173] = 0;
   out_8642760846044671690[174] = 0;
   out_8642760846044671690[175] = 0;
   out_8642760846044671690[176] = 0;
   out_8642760846044671690[177] = 0;
   out_8642760846044671690[178] = 0;
   out_8642760846044671690[179] = 0;
   out_8642760846044671690[180] = 0;
   out_8642760846044671690[181] = 0;
   out_8642760846044671690[182] = 0;
   out_8642760846044671690[183] = 0;
   out_8642760846044671690[184] = 0;
   out_8642760846044671690[185] = 0;
   out_8642760846044671690[186] = 0;
   out_8642760846044671690[187] = 0;
   out_8642760846044671690[188] = 0;
   out_8642760846044671690[189] = 0;
   out_8642760846044671690[190] = 1;
   out_8642760846044671690[191] = 0;
   out_8642760846044671690[192] = 0;
   out_8642760846044671690[193] = 0;
   out_8642760846044671690[194] = 0;
   out_8642760846044671690[195] = 0;
   out_8642760846044671690[196] = 0;
   out_8642760846044671690[197] = 0;
   out_8642760846044671690[198] = 0;
   out_8642760846044671690[199] = 0;
   out_8642760846044671690[200] = 0;
   out_8642760846044671690[201] = 0;
   out_8642760846044671690[202] = 0;
   out_8642760846044671690[203] = 0;
   out_8642760846044671690[204] = 0;
   out_8642760846044671690[205] = 0;
   out_8642760846044671690[206] = 0;
   out_8642760846044671690[207] = 0;
   out_8642760846044671690[208] = 0;
   out_8642760846044671690[209] = 1;
   out_8642760846044671690[210] = 0;
   out_8642760846044671690[211] = 0;
   out_8642760846044671690[212] = 0;
   out_8642760846044671690[213] = 0;
   out_8642760846044671690[214] = 0;
   out_8642760846044671690[215] = 0;
   out_8642760846044671690[216] = 0;
   out_8642760846044671690[217] = 0;
   out_8642760846044671690[218] = 0;
   out_8642760846044671690[219] = 0;
   out_8642760846044671690[220] = 0;
   out_8642760846044671690[221] = 0;
   out_8642760846044671690[222] = 0;
   out_8642760846044671690[223] = 0;
   out_8642760846044671690[224] = 0;
   out_8642760846044671690[225] = 0;
   out_8642760846044671690[226] = 0;
   out_8642760846044671690[227] = 0;
   out_8642760846044671690[228] = 1;
   out_8642760846044671690[229] = 0;
   out_8642760846044671690[230] = 0;
   out_8642760846044671690[231] = 0;
   out_8642760846044671690[232] = 0;
   out_8642760846044671690[233] = 0;
   out_8642760846044671690[234] = 0;
   out_8642760846044671690[235] = 0;
   out_8642760846044671690[236] = 0;
   out_8642760846044671690[237] = 0;
   out_8642760846044671690[238] = 0;
   out_8642760846044671690[239] = 0;
   out_8642760846044671690[240] = 0;
   out_8642760846044671690[241] = 0;
   out_8642760846044671690[242] = 0;
   out_8642760846044671690[243] = 0;
   out_8642760846044671690[244] = 0;
   out_8642760846044671690[245] = 0;
   out_8642760846044671690[246] = 0;
   out_8642760846044671690[247] = 1;
   out_8642760846044671690[248] = 0;
   out_8642760846044671690[249] = 0;
   out_8642760846044671690[250] = 0;
   out_8642760846044671690[251] = 0;
   out_8642760846044671690[252] = 0;
   out_8642760846044671690[253] = 0;
   out_8642760846044671690[254] = 0;
   out_8642760846044671690[255] = 0;
   out_8642760846044671690[256] = 0;
   out_8642760846044671690[257] = 0;
   out_8642760846044671690[258] = 0;
   out_8642760846044671690[259] = 0;
   out_8642760846044671690[260] = 0;
   out_8642760846044671690[261] = 0;
   out_8642760846044671690[262] = 0;
   out_8642760846044671690[263] = 0;
   out_8642760846044671690[264] = 0;
   out_8642760846044671690[265] = 0;
   out_8642760846044671690[266] = 1;
   out_8642760846044671690[267] = 0;
   out_8642760846044671690[268] = 0;
   out_8642760846044671690[269] = 0;
   out_8642760846044671690[270] = 0;
   out_8642760846044671690[271] = 0;
   out_8642760846044671690[272] = 0;
   out_8642760846044671690[273] = 0;
   out_8642760846044671690[274] = 0;
   out_8642760846044671690[275] = 0;
   out_8642760846044671690[276] = 0;
   out_8642760846044671690[277] = 0;
   out_8642760846044671690[278] = 0;
   out_8642760846044671690[279] = 0;
   out_8642760846044671690[280] = 0;
   out_8642760846044671690[281] = 0;
   out_8642760846044671690[282] = 0;
   out_8642760846044671690[283] = 0;
   out_8642760846044671690[284] = 0;
   out_8642760846044671690[285] = 1;
   out_8642760846044671690[286] = 0;
   out_8642760846044671690[287] = 0;
   out_8642760846044671690[288] = 0;
   out_8642760846044671690[289] = 0;
   out_8642760846044671690[290] = 0;
   out_8642760846044671690[291] = 0;
   out_8642760846044671690[292] = 0;
   out_8642760846044671690[293] = 0;
   out_8642760846044671690[294] = 0;
   out_8642760846044671690[295] = 0;
   out_8642760846044671690[296] = 0;
   out_8642760846044671690[297] = 0;
   out_8642760846044671690[298] = 0;
   out_8642760846044671690[299] = 0;
   out_8642760846044671690[300] = 0;
   out_8642760846044671690[301] = 0;
   out_8642760846044671690[302] = 0;
   out_8642760846044671690[303] = 0;
   out_8642760846044671690[304] = 1;
   out_8642760846044671690[305] = 0;
   out_8642760846044671690[306] = 0;
   out_8642760846044671690[307] = 0;
   out_8642760846044671690[308] = 0;
   out_8642760846044671690[309] = 0;
   out_8642760846044671690[310] = 0;
   out_8642760846044671690[311] = 0;
   out_8642760846044671690[312] = 0;
   out_8642760846044671690[313] = 0;
   out_8642760846044671690[314] = 0;
   out_8642760846044671690[315] = 0;
   out_8642760846044671690[316] = 0;
   out_8642760846044671690[317] = 0;
   out_8642760846044671690[318] = 0;
   out_8642760846044671690[319] = 0;
   out_8642760846044671690[320] = 0;
   out_8642760846044671690[321] = 0;
   out_8642760846044671690[322] = 0;
   out_8642760846044671690[323] = 1;
}
void h_4(double *state, double *unused, double *out_5250368503544986640) {
   out_5250368503544986640[0] = state[6] + state[9];
   out_5250368503544986640[1] = state[7] + state[10];
   out_5250368503544986640[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2623486957762128765) {
   out_2623486957762128765[0] = 0;
   out_2623486957762128765[1] = 0;
   out_2623486957762128765[2] = 0;
   out_2623486957762128765[3] = 0;
   out_2623486957762128765[4] = 0;
   out_2623486957762128765[5] = 0;
   out_2623486957762128765[6] = 1;
   out_2623486957762128765[7] = 0;
   out_2623486957762128765[8] = 0;
   out_2623486957762128765[9] = 1;
   out_2623486957762128765[10] = 0;
   out_2623486957762128765[11] = 0;
   out_2623486957762128765[12] = 0;
   out_2623486957762128765[13] = 0;
   out_2623486957762128765[14] = 0;
   out_2623486957762128765[15] = 0;
   out_2623486957762128765[16] = 0;
   out_2623486957762128765[17] = 0;
   out_2623486957762128765[18] = 0;
   out_2623486957762128765[19] = 0;
   out_2623486957762128765[20] = 0;
   out_2623486957762128765[21] = 0;
   out_2623486957762128765[22] = 0;
   out_2623486957762128765[23] = 0;
   out_2623486957762128765[24] = 0;
   out_2623486957762128765[25] = 1;
   out_2623486957762128765[26] = 0;
   out_2623486957762128765[27] = 0;
   out_2623486957762128765[28] = 1;
   out_2623486957762128765[29] = 0;
   out_2623486957762128765[30] = 0;
   out_2623486957762128765[31] = 0;
   out_2623486957762128765[32] = 0;
   out_2623486957762128765[33] = 0;
   out_2623486957762128765[34] = 0;
   out_2623486957762128765[35] = 0;
   out_2623486957762128765[36] = 0;
   out_2623486957762128765[37] = 0;
   out_2623486957762128765[38] = 0;
   out_2623486957762128765[39] = 0;
   out_2623486957762128765[40] = 0;
   out_2623486957762128765[41] = 0;
   out_2623486957762128765[42] = 0;
   out_2623486957762128765[43] = 0;
   out_2623486957762128765[44] = 1;
   out_2623486957762128765[45] = 0;
   out_2623486957762128765[46] = 0;
   out_2623486957762128765[47] = 1;
   out_2623486957762128765[48] = 0;
   out_2623486957762128765[49] = 0;
   out_2623486957762128765[50] = 0;
   out_2623486957762128765[51] = 0;
   out_2623486957762128765[52] = 0;
   out_2623486957762128765[53] = 0;
}
void h_10(double *state, double *unused, double *out_8071284228444890765) {
   out_8071284228444890765[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_8071284228444890765[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_8071284228444890765[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4722609572487961834) {
   out_4722609572487961834[0] = 0;
   out_4722609572487961834[1] = 9.8100000000000005*cos(state[1]);
   out_4722609572487961834[2] = 0;
   out_4722609572487961834[3] = 0;
   out_4722609572487961834[4] = -state[8];
   out_4722609572487961834[5] = state[7];
   out_4722609572487961834[6] = 0;
   out_4722609572487961834[7] = state[5];
   out_4722609572487961834[8] = -state[4];
   out_4722609572487961834[9] = 0;
   out_4722609572487961834[10] = 0;
   out_4722609572487961834[11] = 0;
   out_4722609572487961834[12] = 1;
   out_4722609572487961834[13] = 0;
   out_4722609572487961834[14] = 0;
   out_4722609572487961834[15] = 1;
   out_4722609572487961834[16] = 0;
   out_4722609572487961834[17] = 0;
   out_4722609572487961834[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4722609572487961834[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4722609572487961834[20] = 0;
   out_4722609572487961834[21] = state[8];
   out_4722609572487961834[22] = 0;
   out_4722609572487961834[23] = -state[6];
   out_4722609572487961834[24] = -state[5];
   out_4722609572487961834[25] = 0;
   out_4722609572487961834[26] = state[3];
   out_4722609572487961834[27] = 0;
   out_4722609572487961834[28] = 0;
   out_4722609572487961834[29] = 0;
   out_4722609572487961834[30] = 0;
   out_4722609572487961834[31] = 1;
   out_4722609572487961834[32] = 0;
   out_4722609572487961834[33] = 0;
   out_4722609572487961834[34] = 1;
   out_4722609572487961834[35] = 0;
   out_4722609572487961834[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4722609572487961834[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4722609572487961834[38] = 0;
   out_4722609572487961834[39] = -state[7];
   out_4722609572487961834[40] = state[6];
   out_4722609572487961834[41] = 0;
   out_4722609572487961834[42] = state[4];
   out_4722609572487961834[43] = -state[3];
   out_4722609572487961834[44] = 0;
   out_4722609572487961834[45] = 0;
   out_4722609572487961834[46] = 0;
   out_4722609572487961834[47] = 0;
   out_4722609572487961834[48] = 0;
   out_4722609572487961834[49] = 0;
   out_4722609572487961834[50] = 1;
   out_4722609572487961834[51] = 0;
   out_4722609572487961834[52] = 0;
   out_4722609572487961834[53] = 1;
}
void h_13(double *state, double *unused, double *out_4385668802891689757) {
   out_4385668802891689757[0] = state[3];
   out_4385668802891689757[1] = state[4];
   out_4385668802891689757[2] = state[5];
}
void H_13(double *state, double *unused, double *out_588786867570204036) {
   out_588786867570204036[0] = 0;
   out_588786867570204036[1] = 0;
   out_588786867570204036[2] = 0;
   out_588786867570204036[3] = 1;
   out_588786867570204036[4] = 0;
   out_588786867570204036[5] = 0;
   out_588786867570204036[6] = 0;
   out_588786867570204036[7] = 0;
   out_588786867570204036[8] = 0;
   out_588786867570204036[9] = 0;
   out_588786867570204036[10] = 0;
   out_588786867570204036[11] = 0;
   out_588786867570204036[12] = 0;
   out_588786867570204036[13] = 0;
   out_588786867570204036[14] = 0;
   out_588786867570204036[15] = 0;
   out_588786867570204036[16] = 0;
   out_588786867570204036[17] = 0;
   out_588786867570204036[18] = 0;
   out_588786867570204036[19] = 0;
   out_588786867570204036[20] = 0;
   out_588786867570204036[21] = 0;
   out_588786867570204036[22] = 1;
   out_588786867570204036[23] = 0;
   out_588786867570204036[24] = 0;
   out_588786867570204036[25] = 0;
   out_588786867570204036[26] = 0;
   out_588786867570204036[27] = 0;
   out_588786867570204036[28] = 0;
   out_588786867570204036[29] = 0;
   out_588786867570204036[30] = 0;
   out_588786867570204036[31] = 0;
   out_588786867570204036[32] = 0;
   out_588786867570204036[33] = 0;
   out_588786867570204036[34] = 0;
   out_588786867570204036[35] = 0;
   out_588786867570204036[36] = 0;
   out_588786867570204036[37] = 0;
   out_588786867570204036[38] = 0;
   out_588786867570204036[39] = 0;
   out_588786867570204036[40] = 0;
   out_588786867570204036[41] = 1;
   out_588786867570204036[42] = 0;
   out_588786867570204036[43] = 0;
   out_588786867570204036[44] = 0;
   out_588786867570204036[45] = 0;
   out_588786867570204036[46] = 0;
   out_588786867570204036[47] = 0;
   out_588786867570204036[48] = 0;
   out_588786867570204036[49] = 0;
   out_588786867570204036[50] = 0;
   out_588786867570204036[51] = 0;
   out_588786867570204036[52] = 0;
   out_588786867570204036[53] = 0;
}
void h_14(double *state, double *unused, double *out_7422190683826941327) {
   out_7422190683826941327[0] = state[6];
   out_7422190683826941327[1] = state[7];
   out_7422190683826941327[2] = state[8];
}
void H_14(double *state, double *unused, double *out_1339753898577355764) {
   out_1339753898577355764[0] = 0;
   out_1339753898577355764[1] = 0;
   out_1339753898577355764[2] = 0;
   out_1339753898577355764[3] = 0;
   out_1339753898577355764[4] = 0;
   out_1339753898577355764[5] = 0;
   out_1339753898577355764[6] = 1;
   out_1339753898577355764[7] = 0;
   out_1339753898577355764[8] = 0;
   out_1339753898577355764[9] = 0;
   out_1339753898577355764[10] = 0;
   out_1339753898577355764[11] = 0;
   out_1339753898577355764[12] = 0;
   out_1339753898577355764[13] = 0;
   out_1339753898577355764[14] = 0;
   out_1339753898577355764[15] = 0;
   out_1339753898577355764[16] = 0;
   out_1339753898577355764[17] = 0;
   out_1339753898577355764[18] = 0;
   out_1339753898577355764[19] = 0;
   out_1339753898577355764[20] = 0;
   out_1339753898577355764[21] = 0;
   out_1339753898577355764[22] = 0;
   out_1339753898577355764[23] = 0;
   out_1339753898577355764[24] = 0;
   out_1339753898577355764[25] = 1;
   out_1339753898577355764[26] = 0;
   out_1339753898577355764[27] = 0;
   out_1339753898577355764[28] = 0;
   out_1339753898577355764[29] = 0;
   out_1339753898577355764[30] = 0;
   out_1339753898577355764[31] = 0;
   out_1339753898577355764[32] = 0;
   out_1339753898577355764[33] = 0;
   out_1339753898577355764[34] = 0;
   out_1339753898577355764[35] = 0;
   out_1339753898577355764[36] = 0;
   out_1339753898577355764[37] = 0;
   out_1339753898577355764[38] = 0;
   out_1339753898577355764[39] = 0;
   out_1339753898577355764[40] = 0;
   out_1339753898577355764[41] = 0;
   out_1339753898577355764[42] = 0;
   out_1339753898577355764[43] = 0;
   out_1339753898577355764[44] = 1;
   out_1339753898577355764[45] = 0;
   out_1339753898577355764[46] = 0;
   out_1339753898577355764[47] = 0;
   out_1339753898577355764[48] = 0;
   out_1339753898577355764[49] = 0;
   out_1339753898577355764[50] = 0;
   out_1339753898577355764[51] = 0;
   out_1339753898577355764[52] = 0;
   out_1339753898577355764[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_9164584407942509216) {
  err_fun(nom_x, delta_x, out_9164584407942509216);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7337181499264463942) {
  inv_err_fun(nom_x, true_x, out_7337181499264463942);
}
void pose_H_mod_fun(double *state, double *out_3224594848989829956) {
  H_mod_fun(state, out_3224594848989829956);
}
void pose_f_fun(double *state, double dt, double *out_8557916847491380894) {
  f_fun(state,  dt, out_8557916847491380894);
}
void pose_F_fun(double *state, double dt, double *out_8642760846044671690) {
  F_fun(state,  dt, out_8642760846044671690);
}
void pose_h_4(double *state, double *unused, double *out_5250368503544986640) {
  h_4(state, unused, out_5250368503544986640);
}
void pose_H_4(double *state, double *unused, double *out_2623486957762128765) {
  H_4(state, unused, out_2623486957762128765);
}
void pose_h_10(double *state, double *unused, double *out_8071284228444890765) {
  h_10(state, unused, out_8071284228444890765);
}
void pose_H_10(double *state, double *unused, double *out_4722609572487961834) {
  H_10(state, unused, out_4722609572487961834);
}
void pose_h_13(double *state, double *unused, double *out_4385668802891689757) {
  h_13(state, unused, out_4385668802891689757);
}
void pose_H_13(double *state, double *unused, double *out_588786867570204036) {
  H_13(state, unused, out_588786867570204036);
}
void pose_h_14(double *state, double *unused, double *out_7422190683826941327) {
  h_14(state, unused, out_7422190683826941327);
}
void pose_H_14(double *state, double *unused, double *out_1339753898577355764) {
  H_14(state, unused, out_1339753898577355764);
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
