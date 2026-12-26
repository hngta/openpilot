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
void err_fun(double *nom_x, double *delta_x, double *out_4310275395249265470) {
   out_4310275395249265470[0] = delta_x[0] + nom_x[0];
   out_4310275395249265470[1] = delta_x[1] + nom_x[1];
   out_4310275395249265470[2] = delta_x[2] + nom_x[2];
   out_4310275395249265470[3] = delta_x[3] + nom_x[3];
   out_4310275395249265470[4] = delta_x[4] + nom_x[4];
   out_4310275395249265470[5] = delta_x[5] + nom_x[5];
   out_4310275395249265470[6] = delta_x[6] + nom_x[6];
   out_4310275395249265470[7] = delta_x[7] + nom_x[7];
   out_4310275395249265470[8] = delta_x[8] + nom_x[8];
   out_4310275395249265470[9] = delta_x[9] + nom_x[9];
   out_4310275395249265470[10] = delta_x[10] + nom_x[10];
   out_4310275395249265470[11] = delta_x[11] + nom_x[11];
   out_4310275395249265470[12] = delta_x[12] + nom_x[12];
   out_4310275395249265470[13] = delta_x[13] + nom_x[13];
   out_4310275395249265470[14] = delta_x[14] + nom_x[14];
   out_4310275395249265470[15] = delta_x[15] + nom_x[15];
   out_4310275395249265470[16] = delta_x[16] + nom_x[16];
   out_4310275395249265470[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_942809950427347198) {
   out_942809950427347198[0] = -nom_x[0] + true_x[0];
   out_942809950427347198[1] = -nom_x[1] + true_x[1];
   out_942809950427347198[2] = -nom_x[2] + true_x[2];
   out_942809950427347198[3] = -nom_x[3] + true_x[3];
   out_942809950427347198[4] = -nom_x[4] + true_x[4];
   out_942809950427347198[5] = -nom_x[5] + true_x[5];
   out_942809950427347198[6] = -nom_x[6] + true_x[6];
   out_942809950427347198[7] = -nom_x[7] + true_x[7];
   out_942809950427347198[8] = -nom_x[8] + true_x[8];
   out_942809950427347198[9] = -nom_x[9] + true_x[9];
   out_942809950427347198[10] = -nom_x[10] + true_x[10];
   out_942809950427347198[11] = -nom_x[11] + true_x[11];
   out_942809950427347198[12] = -nom_x[12] + true_x[12];
   out_942809950427347198[13] = -nom_x[13] + true_x[13];
   out_942809950427347198[14] = -nom_x[14] + true_x[14];
   out_942809950427347198[15] = -nom_x[15] + true_x[15];
   out_942809950427347198[16] = -nom_x[16] + true_x[16];
   out_942809950427347198[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_7194336745206369219) {
   out_7194336745206369219[0] = 1.0;
   out_7194336745206369219[1] = 0.0;
   out_7194336745206369219[2] = 0.0;
   out_7194336745206369219[3] = 0.0;
   out_7194336745206369219[4] = 0.0;
   out_7194336745206369219[5] = 0.0;
   out_7194336745206369219[6] = 0.0;
   out_7194336745206369219[7] = 0.0;
   out_7194336745206369219[8] = 0.0;
   out_7194336745206369219[9] = 0.0;
   out_7194336745206369219[10] = 0.0;
   out_7194336745206369219[11] = 0.0;
   out_7194336745206369219[12] = 0.0;
   out_7194336745206369219[13] = 0.0;
   out_7194336745206369219[14] = 0.0;
   out_7194336745206369219[15] = 0.0;
   out_7194336745206369219[16] = 0.0;
   out_7194336745206369219[17] = 0.0;
   out_7194336745206369219[18] = 0.0;
   out_7194336745206369219[19] = 1.0;
   out_7194336745206369219[20] = 0.0;
   out_7194336745206369219[21] = 0.0;
   out_7194336745206369219[22] = 0.0;
   out_7194336745206369219[23] = 0.0;
   out_7194336745206369219[24] = 0.0;
   out_7194336745206369219[25] = 0.0;
   out_7194336745206369219[26] = 0.0;
   out_7194336745206369219[27] = 0.0;
   out_7194336745206369219[28] = 0.0;
   out_7194336745206369219[29] = 0.0;
   out_7194336745206369219[30] = 0.0;
   out_7194336745206369219[31] = 0.0;
   out_7194336745206369219[32] = 0.0;
   out_7194336745206369219[33] = 0.0;
   out_7194336745206369219[34] = 0.0;
   out_7194336745206369219[35] = 0.0;
   out_7194336745206369219[36] = 0.0;
   out_7194336745206369219[37] = 0.0;
   out_7194336745206369219[38] = 1.0;
   out_7194336745206369219[39] = 0.0;
   out_7194336745206369219[40] = 0.0;
   out_7194336745206369219[41] = 0.0;
   out_7194336745206369219[42] = 0.0;
   out_7194336745206369219[43] = 0.0;
   out_7194336745206369219[44] = 0.0;
   out_7194336745206369219[45] = 0.0;
   out_7194336745206369219[46] = 0.0;
   out_7194336745206369219[47] = 0.0;
   out_7194336745206369219[48] = 0.0;
   out_7194336745206369219[49] = 0.0;
   out_7194336745206369219[50] = 0.0;
   out_7194336745206369219[51] = 0.0;
   out_7194336745206369219[52] = 0.0;
   out_7194336745206369219[53] = 0.0;
   out_7194336745206369219[54] = 0.0;
   out_7194336745206369219[55] = 0.0;
   out_7194336745206369219[56] = 0.0;
   out_7194336745206369219[57] = 1.0;
   out_7194336745206369219[58] = 0.0;
   out_7194336745206369219[59] = 0.0;
   out_7194336745206369219[60] = 0.0;
   out_7194336745206369219[61] = 0.0;
   out_7194336745206369219[62] = 0.0;
   out_7194336745206369219[63] = 0.0;
   out_7194336745206369219[64] = 0.0;
   out_7194336745206369219[65] = 0.0;
   out_7194336745206369219[66] = 0.0;
   out_7194336745206369219[67] = 0.0;
   out_7194336745206369219[68] = 0.0;
   out_7194336745206369219[69] = 0.0;
   out_7194336745206369219[70] = 0.0;
   out_7194336745206369219[71] = 0.0;
   out_7194336745206369219[72] = 0.0;
   out_7194336745206369219[73] = 0.0;
   out_7194336745206369219[74] = 0.0;
   out_7194336745206369219[75] = 0.0;
   out_7194336745206369219[76] = 1.0;
   out_7194336745206369219[77] = 0.0;
   out_7194336745206369219[78] = 0.0;
   out_7194336745206369219[79] = 0.0;
   out_7194336745206369219[80] = 0.0;
   out_7194336745206369219[81] = 0.0;
   out_7194336745206369219[82] = 0.0;
   out_7194336745206369219[83] = 0.0;
   out_7194336745206369219[84] = 0.0;
   out_7194336745206369219[85] = 0.0;
   out_7194336745206369219[86] = 0.0;
   out_7194336745206369219[87] = 0.0;
   out_7194336745206369219[88] = 0.0;
   out_7194336745206369219[89] = 0.0;
   out_7194336745206369219[90] = 0.0;
   out_7194336745206369219[91] = 0.0;
   out_7194336745206369219[92] = 0.0;
   out_7194336745206369219[93] = 0.0;
   out_7194336745206369219[94] = 0.0;
   out_7194336745206369219[95] = 1.0;
   out_7194336745206369219[96] = 0.0;
   out_7194336745206369219[97] = 0.0;
   out_7194336745206369219[98] = 0.0;
   out_7194336745206369219[99] = 0.0;
   out_7194336745206369219[100] = 0.0;
   out_7194336745206369219[101] = 0.0;
   out_7194336745206369219[102] = 0.0;
   out_7194336745206369219[103] = 0.0;
   out_7194336745206369219[104] = 0.0;
   out_7194336745206369219[105] = 0.0;
   out_7194336745206369219[106] = 0.0;
   out_7194336745206369219[107] = 0.0;
   out_7194336745206369219[108] = 0.0;
   out_7194336745206369219[109] = 0.0;
   out_7194336745206369219[110] = 0.0;
   out_7194336745206369219[111] = 0.0;
   out_7194336745206369219[112] = 0.0;
   out_7194336745206369219[113] = 0.0;
   out_7194336745206369219[114] = 1.0;
   out_7194336745206369219[115] = 0.0;
   out_7194336745206369219[116] = 0.0;
   out_7194336745206369219[117] = 0.0;
   out_7194336745206369219[118] = 0.0;
   out_7194336745206369219[119] = 0.0;
   out_7194336745206369219[120] = 0.0;
   out_7194336745206369219[121] = 0.0;
   out_7194336745206369219[122] = 0.0;
   out_7194336745206369219[123] = 0.0;
   out_7194336745206369219[124] = 0.0;
   out_7194336745206369219[125] = 0.0;
   out_7194336745206369219[126] = 0.0;
   out_7194336745206369219[127] = 0.0;
   out_7194336745206369219[128] = 0.0;
   out_7194336745206369219[129] = 0.0;
   out_7194336745206369219[130] = 0.0;
   out_7194336745206369219[131] = 0.0;
   out_7194336745206369219[132] = 0.0;
   out_7194336745206369219[133] = 1.0;
   out_7194336745206369219[134] = 0.0;
   out_7194336745206369219[135] = 0.0;
   out_7194336745206369219[136] = 0.0;
   out_7194336745206369219[137] = 0.0;
   out_7194336745206369219[138] = 0.0;
   out_7194336745206369219[139] = 0.0;
   out_7194336745206369219[140] = 0.0;
   out_7194336745206369219[141] = 0.0;
   out_7194336745206369219[142] = 0.0;
   out_7194336745206369219[143] = 0.0;
   out_7194336745206369219[144] = 0.0;
   out_7194336745206369219[145] = 0.0;
   out_7194336745206369219[146] = 0.0;
   out_7194336745206369219[147] = 0.0;
   out_7194336745206369219[148] = 0.0;
   out_7194336745206369219[149] = 0.0;
   out_7194336745206369219[150] = 0.0;
   out_7194336745206369219[151] = 0.0;
   out_7194336745206369219[152] = 1.0;
   out_7194336745206369219[153] = 0.0;
   out_7194336745206369219[154] = 0.0;
   out_7194336745206369219[155] = 0.0;
   out_7194336745206369219[156] = 0.0;
   out_7194336745206369219[157] = 0.0;
   out_7194336745206369219[158] = 0.0;
   out_7194336745206369219[159] = 0.0;
   out_7194336745206369219[160] = 0.0;
   out_7194336745206369219[161] = 0.0;
   out_7194336745206369219[162] = 0.0;
   out_7194336745206369219[163] = 0.0;
   out_7194336745206369219[164] = 0.0;
   out_7194336745206369219[165] = 0.0;
   out_7194336745206369219[166] = 0.0;
   out_7194336745206369219[167] = 0.0;
   out_7194336745206369219[168] = 0.0;
   out_7194336745206369219[169] = 0.0;
   out_7194336745206369219[170] = 0.0;
   out_7194336745206369219[171] = 1.0;
   out_7194336745206369219[172] = 0.0;
   out_7194336745206369219[173] = 0.0;
   out_7194336745206369219[174] = 0.0;
   out_7194336745206369219[175] = 0.0;
   out_7194336745206369219[176] = 0.0;
   out_7194336745206369219[177] = 0.0;
   out_7194336745206369219[178] = 0.0;
   out_7194336745206369219[179] = 0.0;
   out_7194336745206369219[180] = 0.0;
   out_7194336745206369219[181] = 0.0;
   out_7194336745206369219[182] = 0.0;
   out_7194336745206369219[183] = 0.0;
   out_7194336745206369219[184] = 0.0;
   out_7194336745206369219[185] = 0.0;
   out_7194336745206369219[186] = 0.0;
   out_7194336745206369219[187] = 0.0;
   out_7194336745206369219[188] = 0.0;
   out_7194336745206369219[189] = 0.0;
   out_7194336745206369219[190] = 1.0;
   out_7194336745206369219[191] = 0.0;
   out_7194336745206369219[192] = 0.0;
   out_7194336745206369219[193] = 0.0;
   out_7194336745206369219[194] = 0.0;
   out_7194336745206369219[195] = 0.0;
   out_7194336745206369219[196] = 0.0;
   out_7194336745206369219[197] = 0.0;
   out_7194336745206369219[198] = 0.0;
   out_7194336745206369219[199] = 0.0;
   out_7194336745206369219[200] = 0.0;
   out_7194336745206369219[201] = 0.0;
   out_7194336745206369219[202] = 0.0;
   out_7194336745206369219[203] = 0.0;
   out_7194336745206369219[204] = 0.0;
   out_7194336745206369219[205] = 0.0;
   out_7194336745206369219[206] = 0.0;
   out_7194336745206369219[207] = 0.0;
   out_7194336745206369219[208] = 0.0;
   out_7194336745206369219[209] = 1.0;
   out_7194336745206369219[210] = 0.0;
   out_7194336745206369219[211] = 0.0;
   out_7194336745206369219[212] = 0.0;
   out_7194336745206369219[213] = 0.0;
   out_7194336745206369219[214] = 0.0;
   out_7194336745206369219[215] = 0.0;
   out_7194336745206369219[216] = 0.0;
   out_7194336745206369219[217] = 0.0;
   out_7194336745206369219[218] = 0.0;
   out_7194336745206369219[219] = 0.0;
   out_7194336745206369219[220] = 0.0;
   out_7194336745206369219[221] = 0.0;
   out_7194336745206369219[222] = 0.0;
   out_7194336745206369219[223] = 0.0;
   out_7194336745206369219[224] = 0.0;
   out_7194336745206369219[225] = 0.0;
   out_7194336745206369219[226] = 0.0;
   out_7194336745206369219[227] = 0.0;
   out_7194336745206369219[228] = 1.0;
   out_7194336745206369219[229] = 0.0;
   out_7194336745206369219[230] = 0.0;
   out_7194336745206369219[231] = 0.0;
   out_7194336745206369219[232] = 0.0;
   out_7194336745206369219[233] = 0.0;
   out_7194336745206369219[234] = 0.0;
   out_7194336745206369219[235] = 0.0;
   out_7194336745206369219[236] = 0.0;
   out_7194336745206369219[237] = 0.0;
   out_7194336745206369219[238] = 0.0;
   out_7194336745206369219[239] = 0.0;
   out_7194336745206369219[240] = 0.0;
   out_7194336745206369219[241] = 0.0;
   out_7194336745206369219[242] = 0.0;
   out_7194336745206369219[243] = 0.0;
   out_7194336745206369219[244] = 0.0;
   out_7194336745206369219[245] = 0.0;
   out_7194336745206369219[246] = 0.0;
   out_7194336745206369219[247] = 1.0;
   out_7194336745206369219[248] = 0.0;
   out_7194336745206369219[249] = 0.0;
   out_7194336745206369219[250] = 0.0;
   out_7194336745206369219[251] = 0.0;
   out_7194336745206369219[252] = 0.0;
   out_7194336745206369219[253] = 0.0;
   out_7194336745206369219[254] = 0.0;
   out_7194336745206369219[255] = 0.0;
   out_7194336745206369219[256] = 0.0;
   out_7194336745206369219[257] = 0.0;
   out_7194336745206369219[258] = 0.0;
   out_7194336745206369219[259] = 0.0;
   out_7194336745206369219[260] = 0.0;
   out_7194336745206369219[261] = 0.0;
   out_7194336745206369219[262] = 0.0;
   out_7194336745206369219[263] = 0.0;
   out_7194336745206369219[264] = 0.0;
   out_7194336745206369219[265] = 0.0;
   out_7194336745206369219[266] = 1.0;
   out_7194336745206369219[267] = 0.0;
   out_7194336745206369219[268] = 0.0;
   out_7194336745206369219[269] = 0.0;
   out_7194336745206369219[270] = 0.0;
   out_7194336745206369219[271] = 0.0;
   out_7194336745206369219[272] = 0.0;
   out_7194336745206369219[273] = 0.0;
   out_7194336745206369219[274] = 0.0;
   out_7194336745206369219[275] = 0.0;
   out_7194336745206369219[276] = 0.0;
   out_7194336745206369219[277] = 0.0;
   out_7194336745206369219[278] = 0.0;
   out_7194336745206369219[279] = 0.0;
   out_7194336745206369219[280] = 0.0;
   out_7194336745206369219[281] = 0.0;
   out_7194336745206369219[282] = 0.0;
   out_7194336745206369219[283] = 0.0;
   out_7194336745206369219[284] = 0.0;
   out_7194336745206369219[285] = 1.0;
   out_7194336745206369219[286] = 0.0;
   out_7194336745206369219[287] = 0.0;
   out_7194336745206369219[288] = 0.0;
   out_7194336745206369219[289] = 0.0;
   out_7194336745206369219[290] = 0.0;
   out_7194336745206369219[291] = 0.0;
   out_7194336745206369219[292] = 0.0;
   out_7194336745206369219[293] = 0.0;
   out_7194336745206369219[294] = 0.0;
   out_7194336745206369219[295] = 0.0;
   out_7194336745206369219[296] = 0.0;
   out_7194336745206369219[297] = 0.0;
   out_7194336745206369219[298] = 0.0;
   out_7194336745206369219[299] = 0.0;
   out_7194336745206369219[300] = 0.0;
   out_7194336745206369219[301] = 0.0;
   out_7194336745206369219[302] = 0.0;
   out_7194336745206369219[303] = 0.0;
   out_7194336745206369219[304] = 1.0;
   out_7194336745206369219[305] = 0.0;
   out_7194336745206369219[306] = 0.0;
   out_7194336745206369219[307] = 0.0;
   out_7194336745206369219[308] = 0.0;
   out_7194336745206369219[309] = 0.0;
   out_7194336745206369219[310] = 0.0;
   out_7194336745206369219[311] = 0.0;
   out_7194336745206369219[312] = 0.0;
   out_7194336745206369219[313] = 0.0;
   out_7194336745206369219[314] = 0.0;
   out_7194336745206369219[315] = 0.0;
   out_7194336745206369219[316] = 0.0;
   out_7194336745206369219[317] = 0.0;
   out_7194336745206369219[318] = 0.0;
   out_7194336745206369219[319] = 0.0;
   out_7194336745206369219[320] = 0.0;
   out_7194336745206369219[321] = 0.0;
   out_7194336745206369219[322] = 0.0;
   out_7194336745206369219[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_1082852828475848337) {
   out_1082852828475848337[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_1082852828475848337[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_1082852828475848337[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_1082852828475848337[3] = dt*state[12] + state[3];
   out_1082852828475848337[4] = dt*state[13] + state[4];
   out_1082852828475848337[5] = dt*state[14] + state[5];
   out_1082852828475848337[6] = state[6];
   out_1082852828475848337[7] = state[7];
   out_1082852828475848337[8] = state[8];
   out_1082852828475848337[9] = state[9];
   out_1082852828475848337[10] = state[10];
   out_1082852828475848337[11] = state[11];
   out_1082852828475848337[12] = state[12];
   out_1082852828475848337[13] = state[13];
   out_1082852828475848337[14] = state[14];
   out_1082852828475848337[15] = state[15];
   out_1082852828475848337[16] = state[16];
   out_1082852828475848337[17] = state[17];
}
void F_fun(double *state, double dt, double *out_3980076851448167705) {
   out_3980076851448167705[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3980076851448167705[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3980076851448167705[2] = 0;
   out_3980076851448167705[3] = 0;
   out_3980076851448167705[4] = 0;
   out_3980076851448167705[5] = 0;
   out_3980076851448167705[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3980076851448167705[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3980076851448167705[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3980076851448167705[9] = 0;
   out_3980076851448167705[10] = 0;
   out_3980076851448167705[11] = 0;
   out_3980076851448167705[12] = 0;
   out_3980076851448167705[13] = 0;
   out_3980076851448167705[14] = 0;
   out_3980076851448167705[15] = 0;
   out_3980076851448167705[16] = 0;
   out_3980076851448167705[17] = 0;
   out_3980076851448167705[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3980076851448167705[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3980076851448167705[20] = 0;
   out_3980076851448167705[21] = 0;
   out_3980076851448167705[22] = 0;
   out_3980076851448167705[23] = 0;
   out_3980076851448167705[24] = 0;
   out_3980076851448167705[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3980076851448167705[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3980076851448167705[27] = 0;
   out_3980076851448167705[28] = 0;
   out_3980076851448167705[29] = 0;
   out_3980076851448167705[30] = 0;
   out_3980076851448167705[31] = 0;
   out_3980076851448167705[32] = 0;
   out_3980076851448167705[33] = 0;
   out_3980076851448167705[34] = 0;
   out_3980076851448167705[35] = 0;
   out_3980076851448167705[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3980076851448167705[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3980076851448167705[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3980076851448167705[39] = 0;
   out_3980076851448167705[40] = 0;
   out_3980076851448167705[41] = 0;
   out_3980076851448167705[42] = 0;
   out_3980076851448167705[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3980076851448167705[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3980076851448167705[45] = 0;
   out_3980076851448167705[46] = 0;
   out_3980076851448167705[47] = 0;
   out_3980076851448167705[48] = 0;
   out_3980076851448167705[49] = 0;
   out_3980076851448167705[50] = 0;
   out_3980076851448167705[51] = 0;
   out_3980076851448167705[52] = 0;
   out_3980076851448167705[53] = 0;
   out_3980076851448167705[54] = 0;
   out_3980076851448167705[55] = 0;
   out_3980076851448167705[56] = 0;
   out_3980076851448167705[57] = 1;
   out_3980076851448167705[58] = 0;
   out_3980076851448167705[59] = 0;
   out_3980076851448167705[60] = 0;
   out_3980076851448167705[61] = 0;
   out_3980076851448167705[62] = 0;
   out_3980076851448167705[63] = 0;
   out_3980076851448167705[64] = 0;
   out_3980076851448167705[65] = 0;
   out_3980076851448167705[66] = dt;
   out_3980076851448167705[67] = 0;
   out_3980076851448167705[68] = 0;
   out_3980076851448167705[69] = 0;
   out_3980076851448167705[70] = 0;
   out_3980076851448167705[71] = 0;
   out_3980076851448167705[72] = 0;
   out_3980076851448167705[73] = 0;
   out_3980076851448167705[74] = 0;
   out_3980076851448167705[75] = 0;
   out_3980076851448167705[76] = 1;
   out_3980076851448167705[77] = 0;
   out_3980076851448167705[78] = 0;
   out_3980076851448167705[79] = 0;
   out_3980076851448167705[80] = 0;
   out_3980076851448167705[81] = 0;
   out_3980076851448167705[82] = 0;
   out_3980076851448167705[83] = 0;
   out_3980076851448167705[84] = 0;
   out_3980076851448167705[85] = dt;
   out_3980076851448167705[86] = 0;
   out_3980076851448167705[87] = 0;
   out_3980076851448167705[88] = 0;
   out_3980076851448167705[89] = 0;
   out_3980076851448167705[90] = 0;
   out_3980076851448167705[91] = 0;
   out_3980076851448167705[92] = 0;
   out_3980076851448167705[93] = 0;
   out_3980076851448167705[94] = 0;
   out_3980076851448167705[95] = 1;
   out_3980076851448167705[96] = 0;
   out_3980076851448167705[97] = 0;
   out_3980076851448167705[98] = 0;
   out_3980076851448167705[99] = 0;
   out_3980076851448167705[100] = 0;
   out_3980076851448167705[101] = 0;
   out_3980076851448167705[102] = 0;
   out_3980076851448167705[103] = 0;
   out_3980076851448167705[104] = dt;
   out_3980076851448167705[105] = 0;
   out_3980076851448167705[106] = 0;
   out_3980076851448167705[107] = 0;
   out_3980076851448167705[108] = 0;
   out_3980076851448167705[109] = 0;
   out_3980076851448167705[110] = 0;
   out_3980076851448167705[111] = 0;
   out_3980076851448167705[112] = 0;
   out_3980076851448167705[113] = 0;
   out_3980076851448167705[114] = 1;
   out_3980076851448167705[115] = 0;
   out_3980076851448167705[116] = 0;
   out_3980076851448167705[117] = 0;
   out_3980076851448167705[118] = 0;
   out_3980076851448167705[119] = 0;
   out_3980076851448167705[120] = 0;
   out_3980076851448167705[121] = 0;
   out_3980076851448167705[122] = 0;
   out_3980076851448167705[123] = 0;
   out_3980076851448167705[124] = 0;
   out_3980076851448167705[125] = 0;
   out_3980076851448167705[126] = 0;
   out_3980076851448167705[127] = 0;
   out_3980076851448167705[128] = 0;
   out_3980076851448167705[129] = 0;
   out_3980076851448167705[130] = 0;
   out_3980076851448167705[131] = 0;
   out_3980076851448167705[132] = 0;
   out_3980076851448167705[133] = 1;
   out_3980076851448167705[134] = 0;
   out_3980076851448167705[135] = 0;
   out_3980076851448167705[136] = 0;
   out_3980076851448167705[137] = 0;
   out_3980076851448167705[138] = 0;
   out_3980076851448167705[139] = 0;
   out_3980076851448167705[140] = 0;
   out_3980076851448167705[141] = 0;
   out_3980076851448167705[142] = 0;
   out_3980076851448167705[143] = 0;
   out_3980076851448167705[144] = 0;
   out_3980076851448167705[145] = 0;
   out_3980076851448167705[146] = 0;
   out_3980076851448167705[147] = 0;
   out_3980076851448167705[148] = 0;
   out_3980076851448167705[149] = 0;
   out_3980076851448167705[150] = 0;
   out_3980076851448167705[151] = 0;
   out_3980076851448167705[152] = 1;
   out_3980076851448167705[153] = 0;
   out_3980076851448167705[154] = 0;
   out_3980076851448167705[155] = 0;
   out_3980076851448167705[156] = 0;
   out_3980076851448167705[157] = 0;
   out_3980076851448167705[158] = 0;
   out_3980076851448167705[159] = 0;
   out_3980076851448167705[160] = 0;
   out_3980076851448167705[161] = 0;
   out_3980076851448167705[162] = 0;
   out_3980076851448167705[163] = 0;
   out_3980076851448167705[164] = 0;
   out_3980076851448167705[165] = 0;
   out_3980076851448167705[166] = 0;
   out_3980076851448167705[167] = 0;
   out_3980076851448167705[168] = 0;
   out_3980076851448167705[169] = 0;
   out_3980076851448167705[170] = 0;
   out_3980076851448167705[171] = 1;
   out_3980076851448167705[172] = 0;
   out_3980076851448167705[173] = 0;
   out_3980076851448167705[174] = 0;
   out_3980076851448167705[175] = 0;
   out_3980076851448167705[176] = 0;
   out_3980076851448167705[177] = 0;
   out_3980076851448167705[178] = 0;
   out_3980076851448167705[179] = 0;
   out_3980076851448167705[180] = 0;
   out_3980076851448167705[181] = 0;
   out_3980076851448167705[182] = 0;
   out_3980076851448167705[183] = 0;
   out_3980076851448167705[184] = 0;
   out_3980076851448167705[185] = 0;
   out_3980076851448167705[186] = 0;
   out_3980076851448167705[187] = 0;
   out_3980076851448167705[188] = 0;
   out_3980076851448167705[189] = 0;
   out_3980076851448167705[190] = 1;
   out_3980076851448167705[191] = 0;
   out_3980076851448167705[192] = 0;
   out_3980076851448167705[193] = 0;
   out_3980076851448167705[194] = 0;
   out_3980076851448167705[195] = 0;
   out_3980076851448167705[196] = 0;
   out_3980076851448167705[197] = 0;
   out_3980076851448167705[198] = 0;
   out_3980076851448167705[199] = 0;
   out_3980076851448167705[200] = 0;
   out_3980076851448167705[201] = 0;
   out_3980076851448167705[202] = 0;
   out_3980076851448167705[203] = 0;
   out_3980076851448167705[204] = 0;
   out_3980076851448167705[205] = 0;
   out_3980076851448167705[206] = 0;
   out_3980076851448167705[207] = 0;
   out_3980076851448167705[208] = 0;
   out_3980076851448167705[209] = 1;
   out_3980076851448167705[210] = 0;
   out_3980076851448167705[211] = 0;
   out_3980076851448167705[212] = 0;
   out_3980076851448167705[213] = 0;
   out_3980076851448167705[214] = 0;
   out_3980076851448167705[215] = 0;
   out_3980076851448167705[216] = 0;
   out_3980076851448167705[217] = 0;
   out_3980076851448167705[218] = 0;
   out_3980076851448167705[219] = 0;
   out_3980076851448167705[220] = 0;
   out_3980076851448167705[221] = 0;
   out_3980076851448167705[222] = 0;
   out_3980076851448167705[223] = 0;
   out_3980076851448167705[224] = 0;
   out_3980076851448167705[225] = 0;
   out_3980076851448167705[226] = 0;
   out_3980076851448167705[227] = 0;
   out_3980076851448167705[228] = 1;
   out_3980076851448167705[229] = 0;
   out_3980076851448167705[230] = 0;
   out_3980076851448167705[231] = 0;
   out_3980076851448167705[232] = 0;
   out_3980076851448167705[233] = 0;
   out_3980076851448167705[234] = 0;
   out_3980076851448167705[235] = 0;
   out_3980076851448167705[236] = 0;
   out_3980076851448167705[237] = 0;
   out_3980076851448167705[238] = 0;
   out_3980076851448167705[239] = 0;
   out_3980076851448167705[240] = 0;
   out_3980076851448167705[241] = 0;
   out_3980076851448167705[242] = 0;
   out_3980076851448167705[243] = 0;
   out_3980076851448167705[244] = 0;
   out_3980076851448167705[245] = 0;
   out_3980076851448167705[246] = 0;
   out_3980076851448167705[247] = 1;
   out_3980076851448167705[248] = 0;
   out_3980076851448167705[249] = 0;
   out_3980076851448167705[250] = 0;
   out_3980076851448167705[251] = 0;
   out_3980076851448167705[252] = 0;
   out_3980076851448167705[253] = 0;
   out_3980076851448167705[254] = 0;
   out_3980076851448167705[255] = 0;
   out_3980076851448167705[256] = 0;
   out_3980076851448167705[257] = 0;
   out_3980076851448167705[258] = 0;
   out_3980076851448167705[259] = 0;
   out_3980076851448167705[260] = 0;
   out_3980076851448167705[261] = 0;
   out_3980076851448167705[262] = 0;
   out_3980076851448167705[263] = 0;
   out_3980076851448167705[264] = 0;
   out_3980076851448167705[265] = 0;
   out_3980076851448167705[266] = 1;
   out_3980076851448167705[267] = 0;
   out_3980076851448167705[268] = 0;
   out_3980076851448167705[269] = 0;
   out_3980076851448167705[270] = 0;
   out_3980076851448167705[271] = 0;
   out_3980076851448167705[272] = 0;
   out_3980076851448167705[273] = 0;
   out_3980076851448167705[274] = 0;
   out_3980076851448167705[275] = 0;
   out_3980076851448167705[276] = 0;
   out_3980076851448167705[277] = 0;
   out_3980076851448167705[278] = 0;
   out_3980076851448167705[279] = 0;
   out_3980076851448167705[280] = 0;
   out_3980076851448167705[281] = 0;
   out_3980076851448167705[282] = 0;
   out_3980076851448167705[283] = 0;
   out_3980076851448167705[284] = 0;
   out_3980076851448167705[285] = 1;
   out_3980076851448167705[286] = 0;
   out_3980076851448167705[287] = 0;
   out_3980076851448167705[288] = 0;
   out_3980076851448167705[289] = 0;
   out_3980076851448167705[290] = 0;
   out_3980076851448167705[291] = 0;
   out_3980076851448167705[292] = 0;
   out_3980076851448167705[293] = 0;
   out_3980076851448167705[294] = 0;
   out_3980076851448167705[295] = 0;
   out_3980076851448167705[296] = 0;
   out_3980076851448167705[297] = 0;
   out_3980076851448167705[298] = 0;
   out_3980076851448167705[299] = 0;
   out_3980076851448167705[300] = 0;
   out_3980076851448167705[301] = 0;
   out_3980076851448167705[302] = 0;
   out_3980076851448167705[303] = 0;
   out_3980076851448167705[304] = 1;
   out_3980076851448167705[305] = 0;
   out_3980076851448167705[306] = 0;
   out_3980076851448167705[307] = 0;
   out_3980076851448167705[308] = 0;
   out_3980076851448167705[309] = 0;
   out_3980076851448167705[310] = 0;
   out_3980076851448167705[311] = 0;
   out_3980076851448167705[312] = 0;
   out_3980076851448167705[313] = 0;
   out_3980076851448167705[314] = 0;
   out_3980076851448167705[315] = 0;
   out_3980076851448167705[316] = 0;
   out_3980076851448167705[317] = 0;
   out_3980076851448167705[318] = 0;
   out_3980076851448167705[319] = 0;
   out_3980076851448167705[320] = 0;
   out_3980076851448167705[321] = 0;
   out_3980076851448167705[322] = 0;
   out_3980076851448167705[323] = 1;
}
void h_4(double *state, double *unused, double *out_7751840559996850995) {
   out_7751840559996850995[0] = state[6] + state[9];
   out_7751840559996850995[1] = state[7] + state[10];
   out_7751840559996850995[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7480600118659274825) {
   out_7480600118659274825[0] = 0;
   out_7480600118659274825[1] = 0;
   out_7480600118659274825[2] = 0;
   out_7480600118659274825[3] = 0;
   out_7480600118659274825[4] = 0;
   out_7480600118659274825[5] = 0;
   out_7480600118659274825[6] = 1;
   out_7480600118659274825[7] = 0;
   out_7480600118659274825[8] = 0;
   out_7480600118659274825[9] = 1;
   out_7480600118659274825[10] = 0;
   out_7480600118659274825[11] = 0;
   out_7480600118659274825[12] = 0;
   out_7480600118659274825[13] = 0;
   out_7480600118659274825[14] = 0;
   out_7480600118659274825[15] = 0;
   out_7480600118659274825[16] = 0;
   out_7480600118659274825[17] = 0;
   out_7480600118659274825[18] = 0;
   out_7480600118659274825[19] = 0;
   out_7480600118659274825[20] = 0;
   out_7480600118659274825[21] = 0;
   out_7480600118659274825[22] = 0;
   out_7480600118659274825[23] = 0;
   out_7480600118659274825[24] = 0;
   out_7480600118659274825[25] = 1;
   out_7480600118659274825[26] = 0;
   out_7480600118659274825[27] = 0;
   out_7480600118659274825[28] = 1;
   out_7480600118659274825[29] = 0;
   out_7480600118659274825[30] = 0;
   out_7480600118659274825[31] = 0;
   out_7480600118659274825[32] = 0;
   out_7480600118659274825[33] = 0;
   out_7480600118659274825[34] = 0;
   out_7480600118659274825[35] = 0;
   out_7480600118659274825[36] = 0;
   out_7480600118659274825[37] = 0;
   out_7480600118659274825[38] = 0;
   out_7480600118659274825[39] = 0;
   out_7480600118659274825[40] = 0;
   out_7480600118659274825[41] = 0;
   out_7480600118659274825[42] = 0;
   out_7480600118659274825[43] = 0;
   out_7480600118659274825[44] = 1;
   out_7480600118659274825[45] = 0;
   out_7480600118659274825[46] = 0;
   out_7480600118659274825[47] = 1;
   out_7480600118659274825[48] = 0;
   out_7480600118659274825[49] = 0;
   out_7480600118659274825[50] = 0;
   out_7480600118659274825[51] = 0;
   out_7480600118659274825[52] = 0;
   out_7480600118659274825[53] = 0;
}
void h_10(double *state, double *unused, double *out_4137984271379960891) {
   out_4137984271379960891[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4137984271379960891[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4137984271379960891[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_5183846207115229225) {
   out_5183846207115229225[0] = 0;
   out_5183846207115229225[1] = 9.8100000000000005*cos(state[1]);
   out_5183846207115229225[2] = 0;
   out_5183846207115229225[3] = 0;
   out_5183846207115229225[4] = -state[8];
   out_5183846207115229225[5] = state[7];
   out_5183846207115229225[6] = 0;
   out_5183846207115229225[7] = state[5];
   out_5183846207115229225[8] = -state[4];
   out_5183846207115229225[9] = 0;
   out_5183846207115229225[10] = 0;
   out_5183846207115229225[11] = 0;
   out_5183846207115229225[12] = 1;
   out_5183846207115229225[13] = 0;
   out_5183846207115229225[14] = 0;
   out_5183846207115229225[15] = 1;
   out_5183846207115229225[16] = 0;
   out_5183846207115229225[17] = 0;
   out_5183846207115229225[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_5183846207115229225[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_5183846207115229225[20] = 0;
   out_5183846207115229225[21] = state[8];
   out_5183846207115229225[22] = 0;
   out_5183846207115229225[23] = -state[6];
   out_5183846207115229225[24] = -state[5];
   out_5183846207115229225[25] = 0;
   out_5183846207115229225[26] = state[3];
   out_5183846207115229225[27] = 0;
   out_5183846207115229225[28] = 0;
   out_5183846207115229225[29] = 0;
   out_5183846207115229225[30] = 0;
   out_5183846207115229225[31] = 1;
   out_5183846207115229225[32] = 0;
   out_5183846207115229225[33] = 0;
   out_5183846207115229225[34] = 1;
   out_5183846207115229225[35] = 0;
   out_5183846207115229225[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_5183846207115229225[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_5183846207115229225[38] = 0;
   out_5183846207115229225[39] = -state[7];
   out_5183846207115229225[40] = state[6];
   out_5183846207115229225[41] = 0;
   out_5183846207115229225[42] = state[4];
   out_5183846207115229225[43] = -state[3];
   out_5183846207115229225[44] = 0;
   out_5183846207115229225[45] = 0;
   out_5183846207115229225[46] = 0;
   out_5183846207115229225[47] = 0;
   out_5183846207115229225[48] = 0;
   out_5183846207115229225[49] = 0;
   out_5183846207115229225[50] = 1;
   out_5183846207115229225[51] = 0;
   out_5183846207115229225[52] = 0;
   out_5183846207115229225[53] = 1;
}
void h_13(double *state, double *unused, double *out_6332656809843529430) {
   out_6332656809843529430[0] = state[3];
   out_6332656809843529430[1] = state[4];
   out_6332656809843529430[2] = state[5];
}
void H_13(double *state, double *unused, double *out_130031089657426104) {
   out_130031089657426104[0] = 0;
   out_130031089657426104[1] = 0;
   out_130031089657426104[2] = 0;
   out_130031089657426104[3] = 1;
   out_130031089657426104[4] = 0;
   out_130031089657426104[5] = 0;
   out_130031089657426104[6] = 0;
   out_130031089657426104[7] = 0;
   out_130031089657426104[8] = 0;
   out_130031089657426104[9] = 0;
   out_130031089657426104[10] = 0;
   out_130031089657426104[11] = 0;
   out_130031089657426104[12] = 0;
   out_130031089657426104[13] = 0;
   out_130031089657426104[14] = 0;
   out_130031089657426104[15] = 0;
   out_130031089657426104[16] = 0;
   out_130031089657426104[17] = 0;
   out_130031089657426104[18] = 0;
   out_130031089657426104[19] = 0;
   out_130031089657426104[20] = 0;
   out_130031089657426104[21] = 0;
   out_130031089657426104[22] = 1;
   out_130031089657426104[23] = 0;
   out_130031089657426104[24] = 0;
   out_130031089657426104[25] = 0;
   out_130031089657426104[26] = 0;
   out_130031089657426104[27] = 0;
   out_130031089657426104[28] = 0;
   out_130031089657426104[29] = 0;
   out_130031089657426104[30] = 0;
   out_130031089657426104[31] = 0;
   out_130031089657426104[32] = 0;
   out_130031089657426104[33] = 0;
   out_130031089657426104[34] = 0;
   out_130031089657426104[35] = 0;
   out_130031089657426104[36] = 0;
   out_130031089657426104[37] = 0;
   out_130031089657426104[38] = 0;
   out_130031089657426104[39] = 0;
   out_130031089657426104[40] = 0;
   out_130031089657426104[41] = 1;
   out_130031089657426104[42] = 0;
   out_130031089657426104[43] = 0;
   out_130031089657426104[44] = 0;
   out_130031089657426104[45] = 0;
   out_130031089657426104[46] = 0;
   out_130031089657426104[47] = 0;
   out_130031089657426104[48] = 0;
   out_130031089657426104[49] = 0;
   out_130031089657426104[50] = 0;
   out_130031089657426104[51] = 0;
   out_130031089657426104[52] = 0;
   out_130031089657426104[53] = 0;
}
void h_14(double *state, double *unused, double *out_5643462094122302826) {
   out_5643462094122302826[0] = state[6];
   out_5643462094122302826[1] = state[7];
   out_5643462094122302826[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7883355522754904495) {
   out_7883355522754904495[0] = 0;
   out_7883355522754904495[1] = 0;
   out_7883355522754904495[2] = 0;
   out_7883355522754904495[3] = 0;
   out_7883355522754904495[4] = 0;
   out_7883355522754904495[5] = 0;
   out_7883355522754904495[6] = 1;
   out_7883355522754904495[7] = 0;
   out_7883355522754904495[8] = 0;
   out_7883355522754904495[9] = 0;
   out_7883355522754904495[10] = 0;
   out_7883355522754904495[11] = 0;
   out_7883355522754904495[12] = 0;
   out_7883355522754904495[13] = 0;
   out_7883355522754904495[14] = 0;
   out_7883355522754904495[15] = 0;
   out_7883355522754904495[16] = 0;
   out_7883355522754904495[17] = 0;
   out_7883355522754904495[18] = 0;
   out_7883355522754904495[19] = 0;
   out_7883355522754904495[20] = 0;
   out_7883355522754904495[21] = 0;
   out_7883355522754904495[22] = 0;
   out_7883355522754904495[23] = 0;
   out_7883355522754904495[24] = 0;
   out_7883355522754904495[25] = 1;
   out_7883355522754904495[26] = 0;
   out_7883355522754904495[27] = 0;
   out_7883355522754904495[28] = 0;
   out_7883355522754904495[29] = 0;
   out_7883355522754904495[30] = 0;
   out_7883355522754904495[31] = 0;
   out_7883355522754904495[32] = 0;
   out_7883355522754904495[33] = 0;
   out_7883355522754904495[34] = 0;
   out_7883355522754904495[35] = 0;
   out_7883355522754904495[36] = 0;
   out_7883355522754904495[37] = 0;
   out_7883355522754904495[38] = 0;
   out_7883355522754904495[39] = 0;
   out_7883355522754904495[40] = 0;
   out_7883355522754904495[41] = 0;
   out_7883355522754904495[42] = 0;
   out_7883355522754904495[43] = 0;
   out_7883355522754904495[44] = 1;
   out_7883355522754904495[45] = 0;
   out_7883355522754904495[46] = 0;
   out_7883355522754904495[47] = 0;
   out_7883355522754904495[48] = 0;
   out_7883355522754904495[49] = 0;
   out_7883355522754904495[50] = 0;
   out_7883355522754904495[51] = 0;
   out_7883355522754904495[52] = 0;
   out_7883355522754904495[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_4310275395249265470) {
  err_fun(nom_x, delta_x, out_4310275395249265470);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_942809950427347198) {
  inv_err_fun(nom_x, true_x, out_942809950427347198);
}
void pose_H_mod_fun(double *state, double *out_7194336745206369219) {
  H_mod_fun(state, out_7194336745206369219);
}
void pose_f_fun(double *state, double dt, double *out_1082852828475848337) {
  f_fun(state,  dt, out_1082852828475848337);
}
void pose_F_fun(double *state, double dt, double *out_3980076851448167705) {
  F_fun(state,  dt, out_3980076851448167705);
}
void pose_h_4(double *state, double *unused, double *out_7751840559996850995) {
  h_4(state, unused, out_7751840559996850995);
}
void pose_H_4(double *state, double *unused, double *out_7480600118659274825) {
  H_4(state, unused, out_7480600118659274825);
}
void pose_h_10(double *state, double *unused, double *out_4137984271379960891) {
  h_10(state, unused, out_4137984271379960891);
}
void pose_H_10(double *state, double *unused, double *out_5183846207115229225) {
  H_10(state, unused, out_5183846207115229225);
}
void pose_h_13(double *state, double *unused, double *out_6332656809843529430) {
  h_13(state, unused, out_6332656809843529430);
}
void pose_H_13(double *state, double *unused, double *out_130031089657426104) {
  H_13(state, unused, out_130031089657426104);
}
void pose_h_14(double *state, double *unused, double *out_5643462094122302826) {
  h_14(state, unused, out_5643462094122302826);
}
void pose_H_14(double *state, double *unused, double *out_7883355522754904495) {
  H_14(state, unused, out_7883355522754904495);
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
