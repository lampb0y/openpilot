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
void err_fun(double *nom_x, double *delta_x, double *out_773370671703603838) {
   out_773370671703603838[0] = delta_x[0] + nom_x[0];
   out_773370671703603838[1] = delta_x[1] + nom_x[1];
   out_773370671703603838[2] = delta_x[2] + nom_x[2];
   out_773370671703603838[3] = delta_x[3] + nom_x[3];
   out_773370671703603838[4] = delta_x[4] + nom_x[4];
   out_773370671703603838[5] = delta_x[5] + nom_x[5];
   out_773370671703603838[6] = delta_x[6] + nom_x[6];
   out_773370671703603838[7] = delta_x[7] + nom_x[7];
   out_773370671703603838[8] = delta_x[8] + nom_x[8];
   out_773370671703603838[9] = delta_x[9] + nom_x[9];
   out_773370671703603838[10] = delta_x[10] + nom_x[10];
   out_773370671703603838[11] = delta_x[11] + nom_x[11];
   out_773370671703603838[12] = delta_x[12] + nom_x[12];
   out_773370671703603838[13] = delta_x[13] + nom_x[13];
   out_773370671703603838[14] = delta_x[14] + nom_x[14];
   out_773370671703603838[15] = delta_x[15] + nom_x[15];
   out_773370671703603838[16] = delta_x[16] + nom_x[16];
   out_773370671703603838[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8953554030078565834) {
   out_8953554030078565834[0] = -nom_x[0] + true_x[0];
   out_8953554030078565834[1] = -nom_x[1] + true_x[1];
   out_8953554030078565834[2] = -nom_x[2] + true_x[2];
   out_8953554030078565834[3] = -nom_x[3] + true_x[3];
   out_8953554030078565834[4] = -nom_x[4] + true_x[4];
   out_8953554030078565834[5] = -nom_x[5] + true_x[5];
   out_8953554030078565834[6] = -nom_x[6] + true_x[6];
   out_8953554030078565834[7] = -nom_x[7] + true_x[7];
   out_8953554030078565834[8] = -nom_x[8] + true_x[8];
   out_8953554030078565834[9] = -nom_x[9] + true_x[9];
   out_8953554030078565834[10] = -nom_x[10] + true_x[10];
   out_8953554030078565834[11] = -nom_x[11] + true_x[11];
   out_8953554030078565834[12] = -nom_x[12] + true_x[12];
   out_8953554030078565834[13] = -nom_x[13] + true_x[13];
   out_8953554030078565834[14] = -nom_x[14] + true_x[14];
   out_8953554030078565834[15] = -nom_x[15] + true_x[15];
   out_8953554030078565834[16] = -nom_x[16] + true_x[16];
   out_8953554030078565834[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_7781934983198020357) {
   out_7781934983198020357[0] = 1.0;
   out_7781934983198020357[1] = 0.0;
   out_7781934983198020357[2] = 0.0;
   out_7781934983198020357[3] = 0.0;
   out_7781934983198020357[4] = 0.0;
   out_7781934983198020357[5] = 0.0;
   out_7781934983198020357[6] = 0.0;
   out_7781934983198020357[7] = 0.0;
   out_7781934983198020357[8] = 0.0;
   out_7781934983198020357[9] = 0.0;
   out_7781934983198020357[10] = 0.0;
   out_7781934983198020357[11] = 0.0;
   out_7781934983198020357[12] = 0.0;
   out_7781934983198020357[13] = 0.0;
   out_7781934983198020357[14] = 0.0;
   out_7781934983198020357[15] = 0.0;
   out_7781934983198020357[16] = 0.0;
   out_7781934983198020357[17] = 0.0;
   out_7781934983198020357[18] = 0.0;
   out_7781934983198020357[19] = 1.0;
   out_7781934983198020357[20] = 0.0;
   out_7781934983198020357[21] = 0.0;
   out_7781934983198020357[22] = 0.0;
   out_7781934983198020357[23] = 0.0;
   out_7781934983198020357[24] = 0.0;
   out_7781934983198020357[25] = 0.0;
   out_7781934983198020357[26] = 0.0;
   out_7781934983198020357[27] = 0.0;
   out_7781934983198020357[28] = 0.0;
   out_7781934983198020357[29] = 0.0;
   out_7781934983198020357[30] = 0.0;
   out_7781934983198020357[31] = 0.0;
   out_7781934983198020357[32] = 0.0;
   out_7781934983198020357[33] = 0.0;
   out_7781934983198020357[34] = 0.0;
   out_7781934983198020357[35] = 0.0;
   out_7781934983198020357[36] = 0.0;
   out_7781934983198020357[37] = 0.0;
   out_7781934983198020357[38] = 1.0;
   out_7781934983198020357[39] = 0.0;
   out_7781934983198020357[40] = 0.0;
   out_7781934983198020357[41] = 0.0;
   out_7781934983198020357[42] = 0.0;
   out_7781934983198020357[43] = 0.0;
   out_7781934983198020357[44] = 0.0;
   out_7781934983198020357[45] = 0.0;
   out_7781934983198020357[46] = 0.0;
   out_7781934983198020357[47] = 0.0;
   out_7781934983198020357[48] = 0.0;
   out_7781934983198020357[49] = 0.0;
   out_7781934983198020357[50] = 0.0;
   out_7781934983198020357[51] = 0.0;
   out_7781934983198020357[52] = 0.0;
   out_7781934983198020357[53] = 0.0;
   out_7781934983198020357[54] = 0.0;
   out_7781934983198020357[55] = 0.0;
   out_7781934983198020357[56] = 0.0;
   out_7781934983198020357[57] = 1.0;
   out_7781934983198020357[58] = 0.0;
   out_7781934983198020357[59] = 0.0;
   out_7781934983198020357[60] = 0.0;
   out_7781934983198020357[61] = 0.0;
   out_7781934983198020357[62] = 0.0;
   out_7781934983198020357[63] = 0.0;
   out_7781934983198020357[64] = 0.0;
   out_7781934983198020357[65] = 0.0;
   out_7781934983198020357[66] = 0.0;
   out_7781934983198020357[67] = 0.0;
   out_7781934983198020357[68] = 0.0;
   out_7781934983198020357[69] = 0.0;
   out_7781934983198020357[70] = 0.0;
   out_7781934983198020357[71] = 0.0;
   out_7781934983198020357[72] = 0.0;
   out_7781934983198020357[73] = 0.0;
   out_7781934983198020357[74] = 0.0;
   out_7781934983198020357[75] = 0.0;
   out_7781934983198020357[76] = 1.0;
   out_7781934983198020357[77] = 0.0;
   out_7781934983198020357[78] = 0.0;
   out_7781934983198020357[79] = 0.0;
   out_7781934983198020357[80] = 0.0;
   out_7781934983198020357[81] = 0.0;
   out_7781934983198020357[82] = 0.0;
   out_7781934983198020357[83] = 0.0;
   out_7781934983198020357[84] = 0.0;
   out_7781934983198020357[85] = 0.0;
   out_7781934983198020357[86] = 0.0;
   out_7781934983198020357[87] = 0.0;
   out_7781934983198020357[88] = 0.0;
   out_7781934983198020357[89] = 0.0;
   out_7781934983198020357[90] = 0.0;
   out_7781934983198020357[91] = 0.0;
   out_7781934983198020357[92] = 0.0;
   out_7781934983198020357[93] = 0.0;
   out_7781934983198020357[94] = 0.0;
   out_7781934983198020357[95] = 1.0;
   out_7781934983198020357[96] = 0.0;
   out_7781934983198020357[97] = 0.0;
   out_7781934983198020357[98] = 0.0;
   out_7781934983198020357[99] = 0.0;
   out_7781934983198020357[100] = 0.0;
   out_7781934983198020357[101] = 0.0;
   out_7781934983198020357[102] = 0.0;
   out_7781934983198020357[103] = 0.0;
   out_7781934983198020357[104] = 0.0;
   out_7781934983198020357[105] = 0.0;
   out_7781934983198020357[106] = 0.0;
   out_7781934983198020357[107] = 0.0;
   out_7781934983198020357[108] = 0.0;
   out_7781934983198020357[109] = 0.0;
   out_7781934983198020357[110] = 0.0;
   out_7781934983198020357[111] = 0.0;
   out_7781934983198020357[112] = 0.0;
   out_7781934983198020357[113] = 0.0;
   out_7781934983198020357[114] = 1.0;
   out_7781934983198020357[115] = 0.0;
   out_7781934983198020357[116] = 0.0;
   out_7781934983198020357[117] = 0.0;
   out_7781934983198020357[118] = 0.0;
   out_7781934983198020357[119] = 0.0;
   out_7781934983198020357[120] = 0.0;
   out_7781934983198020357[121] = 0.0;
   out_7781934983198020357[122] = 0.0;
   out_7781934983198020357[123] = 0.0;
   out_7781934983198020357[124] = 0.0;
   out_7781934983198020357[125] = 0.0;
   out_7781934983198020357[126] = 0.0;
   out_7781934983198020357[127] = 0.0;
   out_7781934983198020357[128] = 0.0;
   out_7781934983198020357[129] = 0.0;
   out_7781934983198020357[130] = 0.0;
   out_7781934983198020357[131] = 0.0;
   out_7781934983198020357[132] = 0.0;
   out_7781934983198020357[133] = 1.0;
   out_7781934983198020357[134] = 0.0;
   out_7781934983198020357[135] = 0.0;
   out_7781934983198020357[136] = 0.0;
   out_7781934983198020357[137] = 0.0;
   out_7781934983198020357[138] = 0.0;
   out_7781934983198020357[139] = 0.0;
   out_7781934983198020357[140] = 0.0;
   out_7781934983198020357[141] = 0.0;
   out_7781934983198020357[142] = 0.0;
   out_7781934983198020357[143] = 0.0;
   out_7781934983198020357[144] = 0.0;
   out_7781934983198020357[145] = 0.0;
   out_7781934983198020357[146] = 0.0;
   out_7781934983198020357[147] = 0.0;
   out_7781934983198020357[148] = 0.0;
   out_7781934983198020357[149] = 0.0;
   out_7781934983198020357[150] = 0.0;
   out_7781934983198020357[151] = 0.0;
   out_7781934983198020357[152] = 1.0;
   out_7781934983198020357[153] = 0.0;
   out_7781934983198020357[154] = 0.0;
   out_7781934983198020357[155] = 0.0;
   out_7781934983198020357[156] = 0.0;
   out_7781934983198020357[157] = 0.0;
   out_7781934983198020357[158] = 0.0;
   out_7781934983198020357[159] = 0.0;
   out_7781934983198020357[160] = 0.0;
   out_7781934983198020357[161] = 0.0;
   out_7781934983198020357[162] = 0.0;
   out_7781934983198020357[163] = 0.0;
   out_7781934983198020357[164] = 0.0;
   out_7781934983198020357[165] = 0.0;
   out_7781934983198020357[166] = 0.0;
   out_7781934983198020357[167] = 0.0;
   out_7781934983198020357[168] = 0.0;
   out_7781934983198020357[169] = 0.0;
   out_7781934983198020357[170] = 0.0;
   out_7781934983198020357[171] = 1.0;
   out_7781934983198020357[172] = 0.0;
   out_7781934983198020357[173] = 0.0;
   out_7781934983198020357[174] = 0.0;
   out_7781934983198020357[175] = 0.0;
   out_7781934983198020357[176] = 0.0;
   out_7781934983198020357[177] = 0.0;
   out_7781934983198020357[178] = 0.0;
   out_7781934983198020357[179] = 0.0;
   out_7781934983198020357[180] = 0.0;
   out_7781934983198020357[181] = 0.0;
   out_7781934983198020357[182] = 0.0;
   out_7781934983198020357[183] = 0.0;
   out_7781934983198020357[184] = 0.0;
   out_7781934983198020357[185] = 0.0;
   out_7781934983198020357[186] = 0.0;
   out_7781934983198020357[187] = 0.0;
   out_7781934983198020357[188] = 0.0;
   out_7781934983198020357[189] = 0.0;
   out_7781934983198020357[190] = 1.0;
   out_7781934983198020357[191] = 0.0;
   out_7781934983198020357[192] = 0.0;
   out_7781934983198020357[193] = 0.0;
   out_7781934983198020357[194] = 0.0;
   out_7781934983198020357[195] = 0.0;
   out_7781934983198020357[196] = 0.0;
   out_7781934983198020357[197] = 0.0;
   out_7781934983198020357[198] = 0.0;
   out_7781934983198020357[199] = 0.0;
   out_7781934983198020357[200] = 0.0;
   out_7781934983198020357[201] = 0.0;
   out_7781934983198020357[202] = 0.0;
   out_7781934983198020357[203] = 0.0;
   out_7781934983198020357[204] = 0.0;
   out_7781934983198020357[205] = 0.0;
   out_7781934983198020357[206] = 0.0;
   out_7781934983198020357[207] = 0.0;
   out_7781934983198020357[208] = 0.0;
   out_7781934983198020357[209] = 1.0;
   out_7781934983198020357[210] = 0.0;
   out_7781934983198020357[211] = 0.0;
   out_7781934983198020357[212] = 0.0;
   out_7781934983198020357[213] = 0.0;
   out_7781934983198020357[214] = 0.0;
   out_7781934983198020357[215] = 0.0;
   out_7781934983198020357[216] = 0.0;
   out_7781934983198020357[217] = 0.0;
   out_7781934983198020357[218] = 0.0;
   out_7781934983198020357[219] = 0.0;
   out_7781934983198020357[220] = 0.0;
   out_7781934983198020357[221] = 0.0;
   out_7781934983198020357[222] = 0.0;
   out_7781934983198020357[223] = 0.0;
   out_7781934983198020357[224] = 0.0;
   out_7781934983198020357[225] = 0.0;
   out_7781934983198020357[226] = 0.0;
   out_7781934983198020357[227] = 0.0;
   out_7781934983198020357[228] = 1.0;
   out_7781934983198020357[229] = 0.0;
   out_7781934983198020357[230] = 0.0;
   out_7781934983198020357[231] = 0.0;
   out_7781934983198020357[232] = 0.0;
   out_7781934983198020357[233] = 0.0;
   out_7781934983198020357[234] = 0.0;
   out_7781934983198020357[235] = 0.0;
   out_7781934983198020357[236] = 0.0;
   out_7781934983198020357[237] = 0.0;
   out_7781934983198020357[238] = 0.0;
   out_7781934983198020357[239] = 0.0;
   out_7781934983198020357[240] = 0.0;
   out_7781934983198020357[241] = 0.0;
   out_7781934983198020357[242] = 0.0;
   out_7781934983198020357[243] = 0.0;
   out_7781934983198020357[244] = 0.0;
   out_7781934983198020357[245] = 0.0;
   out_7781934983198020357[246] = 0.0;
   out_7781934983198020357[247] = 1.0;
   out_7781934983198020357[248] = 0.0;
   out_7781934983198020357[249] = 0.0;
   out_7781934983198020357[250] = 0.0;
   out_7781934983198020357[251] = 0.0;
   out_7781934983198020357[252] = 0.0;
   out_7781934983198020357[253] = 0.0;
   out_7781934983198020357[254] = 0.0;
   out_7781934983198020357[255] = 0.0;
   out_7781934983198020357[256] = 0.0;
   out_7781934983198020357[257] = 0.0;
   out_7781934983198020357[258] = 0.0;
   out_7781934983198020357[259] = 0.0;
   out_7781934983198020357[260] = 0.0;
   out_7781934983198020357[261] = 0.0;
   out_7781934983198020357[262] = 0.0;
   out_7781934983198020357[263] = 0.0;
   out_7781934983198020357[264] = 0.0;
   out_7781934983198020357[265] = 0.0;
   out_7781934983198020357[266] = 1.0;
   out_7781934983198020357[267] = 0.0;
   out_7781934983198020357[268] = 0.0;
   out_7781934983198020357[269] = 0.0;
   out_7781934983198020357[270] = 0.0;
   out_7781934983198020357[271] = 0.0;
   out_7781934983198020357[272] = 0.0;
   out_7781934983198020357[273] = 0.0;
   out_7781934983198020357[274] = 0.0;
   out_7781934983198020357[275] = 0.0;
   out_7781934983198020357[276] = 0.0;
   out_7781934983198020357[277] = 0.0;
   out_7781934983198020357[278] = 0.0;
   out_7781934983198020357[279] = 0.0;
   out_7781934983198020357[280] = 0.0;
   out_7781934983198020357[281] = 0.0;
   out_7781934983198020357[282] = 0.0;
   out_7781934983198020357[283] = 0.0;
   out_7781934983198020357[284] = 0.0;
   out_7781934983198020357[285] = 1.0;
   out_7781934983198020357[286] = 0.0;
   out_7781934983198020357[287] = 0.0;
   out_7781934983198020357[288] = 0.0;
   out_7781934983198020357[289] = 0.0;
   out_7781934983198020357[290] = 0.0;
   out_7781934983198020357[291] = 0.0;
   out_7781934983198020357[292] = 0.0;
   out_7781934983198020357[293] = 0.0;
   out_7781934983198020357[294] = 0.0;
   out_7781934983198020357[295] = 0.0;
   out_7781934983198020357[296] = 0.0;
   out_7781934983198020357[297] = 0.0;
   out_7781934983198020357[298] = 0.0;
   out_7781934983198020357[299] = 0.0;
   out_7781934983198020357[300] = 0.0;
   out_7781934983198020357[301] = 0.0;
   out_7781934983198020357[302] = 0.0;
   out_7781934983198020357[303] = 0.0;
   out_7781934983198020357[304] = 1.0;
   out_7781934983198020357[305] = 0.0;
   out_7781934983198020357[306] = 0.0;
   out_7781934983198020357[307] = 0.0;
   out_7781934983198020357[308] = 0.0;
   out_7781934983198020357[309] = 0.0;
   out_7781934983198020357[310] = 0.0;
   out_7781934983198020357[311] = 0.0;
   out_7781934983198020357[312] = 0.0;
   out_7781934983198020357[313] = 0.0;
   out_7781934983198020357[314] = 0.0;
   out_7781934983198020357[315] = 0.0;
   out_7781934983198020357[316] = 0.0;
   out_7781934983198020357[317] = 0.0;
   out_7781934983198020357[318] = 0.0;
   out_7781934983198020357[319] = 0.0;
   out_7781934983198020357[320] = 0.0;
   out_7781934983198020357[321] = 0.0;
   out_7781934983198020357[322] = 0.0;
   out_7781934983198020357[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4907348109818670265) {
   out_4907348109818670265[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4907348109818670265[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4907348109818670265[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4907348109818670265[3] = dt*state[12] + state[3];
   out_4907348109818670265[4] = dt*state[13] + state[4];
   out_4907348109818670265[5] = dt*state[14] + state[5];
   out_4907348109818670265[6] = state[6];
   out_4907348109818670265[7] = state[7];
   out_4907348109818670265[8] = state[8];
   out_4907348109818670265[9] = state[9];
   out_4907348109818670265[10] = state[10];
   out_4907348109818670265[11] = state[11];
   out_4907348109818670265[12] = state[12];
   out_4907348109818670265[13] = state[13];
   out_4907348109818670265[14] = state[14];
   out_4907348109818670265[15] = state[15];
   out_4907348109818670265[16] = state[16];
   out_4907348109818670265[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1881850016715199508) {
   out_1881850016715199508[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1881850016715199508[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1881850016715199508[2] = 0;
   out_1881850016715199508[3] = 0;
   out_1881850016715199508[4] = 0;
   out_1881850016715199508[5] = 0;
   out_1881850016715199508[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1881850016715199508[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1881850016715199508[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1881850016715199508[9] = 0;
   out_1881850016715199508[10] = 0;
   out_1881850016715199508[11] = 0;
   out_1881850016715199508[12] = 0;
   out_1881850016715199508[13] = 0;
   out_1881850016715199508[14] = 0;
   out_1881850016715199508[15] = 0;
   out_1881850016715199508[16] = 0;
   out_1881850016715199508[17] = 0;
   out_1881850016715199508[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1881850016715199508[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1881850016715199508[20] = 0;
   out_1881850016715199508[21] = 0;
   out_1881850016715199508[22] = 0;
   out_1881850016715199508[23] = 0;
   out_1881850016715199508[24] = 0;
   out_1881850016715199508[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1881850016715199508[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1881850016715199508[27] = 0;
   out_1881850016715199508[28] = 0;
   out_1881850016715199508[29] = 0;
   out_1881850016715199508[30] = 0;
   out_1881850016715199508[31] = 0;
   out_1881850016715199508[32] = 0;
   out_1881850016715199508[33] = 0;
   out_1881850016715199508[34] = 0;
   out_1881850016715199508[35] = 0;
   out_1881850016715199508[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1881850016715199508[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1881850016715199508[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1881850016715199508[39] = 0;
   out_1881850016715199508[40] = 0;
   out_1881850016715199508[41] = 0;
   out_1881850016715199508[42] = 0;
   out_1881850016715199508[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1881850016715199508[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1881850016715199508[45] = 0;
   out_1881850016715199508[46] = 0;
   out_1881850016715199508[47] = 0;
   out_1881850016715199508[48] = 0;
   out_1881850016715199508[49] = 0;
   out_1881850016715199508[50] = 0;
   out_1881850016715199508[51] = 0;
   out_1881850016715199508[52] = 0;
   out_1881850016715199508[53] = 0;
   out_1881850016715199508[54] = 0;
   out_1881850016715199508[55] = 0;
   out_1881850016715199508[56] = 0;
   out_1881850016715199508[57] = 1;
   out_1881850016715199508[58] = 0;
   out_1881850016715199508[59] = 0;
   out_1881850016715199508[60] = 0;
   out_1881850016715199508[61] = 0;
   out_1881850016715199508[62] = 0;
   out_1881850016715199508[63] = 0;
   out_1881850016715199508[64] = 0;
   out_1881850016715199508[65] = 0;
   out_1881850016715199508[66] = dt;
   out_1881850016715199508[67] = 0;
   out_1881850016715199508[68] = 0;
   out_1881850016715199508[69] = 0;
   out_1881850016715199508[70] = 0;
   out_1881850016715199508[71] = 0;
   out_1881850016715199508[72] = 0;
   out_1881850016715199508[73] = 0;
   out_1881850016715199508[74] = 0;
   out_1881850016715199508[75] = 0;
   out_1881850016715199508[76] = 1;
   out_1881850016715199508[77] = 0;
   out_1881850016715199508[78] = 0;
   out_1881850016715199508[79] = 0;
   out_1881850016715199508[80] = 0;
   out_1881850016715199508[81] = 0;
   out_1881850016715199508[82] = 0;
   out_1881850016715199508[83] = 0;
   out_1881850016715199508[84] = 0;
   out_1881850016715199508[85] = dt;
   out_1881850016715199508[86] = 0;
   out_1881850016715199508[87] = 0;
   out_1881850016715199508[88] = 0;
   out_1881850016715199508[89] = 0;
   out_1881850016715199508[90] = 0;
   out_1881850016715199508[91] = 0;
   out_1881850016715199508[92] = 0;
   out_1881850016715199508[93] = 0;
   out_1881850016715199508[94] = 0;
   out_1881850016715199508[95] = 1;
   out_1881850016715199508[96] = 0;
   out_1881850016715199508[97] = 0;
   out_1881850016715199508[98] = 0;
   out_1881850016715199508[99] = 0;
   out_1881850016715199508[100] = 0;
   out_1881850016715199508[101] = 0;
   out_1881850016715199508[102] = 0;
   out_1881850016715199508[103] = 0;
   out_1881850016715199508[104] = dt;
   out_1881850016715199508[105] = 0;
   out_1881850016715199508[106] = 0;
   out_1881850016715199508[107] = 0;
   out_1881850016715199508[108] = 0;
   out_1881850016715199508[109] = 0;
   out_1881850016715199508[110] = 0;
   out_1881850016715199508[111] = 0;
   out_1881850016715199508[112] = 0;
   out_1881850016715199508[113] = 0;
   out_1881850016715199508[114] = 1;
   out_1881850016715199508[115] = 0;
   out_1881850016715199508[116] = 0;
   out_1881850016715199508[117] = 0;
   out_1881850016715199508[118] = 0;
   out_1881850016715199508[119] = 0;
   out_1881850016715199508[120] = 0;
   out_1881850016715199508[121] = 0;
   out_1881850016715199508[122] = 0;
   out_1881850016715199508[123] = 0;
   out_1881850016715199508[124] = 0;
   out_1881850016715199508[125] = 0;
   out_1881850016715199508[126] = 0;
   out_1881850016715199508[127] = 0;
   out_1881850016715199508[128] = 0;
   out_1881850016715199508[129] = 0;
   out_1881850016715199508[130] = 0;
   out_1881850016715199508[131] = 0;
   out_1881850016715199508[132] = 0;
   out_1881850016715199508[133] = 1;
   out_1881850016715199508[134] = 0;
   out_1881850016715199508[135] = 0;
   out_1881850016715199508[136] = 0;
   out_1881850016715199508[137] = 0;
   out_1881850016715199508[138] = 0;
   out_1881850016715199508[139] = 0;
   out_1881850016715199508[140] = 0;
   out_1881850016715199508[141] = 0;
   out_1881850016715199508[142] = 0;
   out_1881850016715199508[143] = 0;
   out_1881850016715199508[144] = 0;
   out_1881850016715199508[145] = 0;
   out_1881850016715199508[146] = 0;
   out_1881850016715199508[147] = 0;
   out_1881850016715199508[148] = 0;
   out_1881850016715199508[149] = 0;
   out_1881850016715199508[150] = 0;
   out_1881850016715199508[151] = 0;
   out_1881850016715199508[152] = 1;
   out_1881850016715199508[153] = 0;
   out_1881850016715199508[154] = 0;
   out_1881850016715199508[155] = 0;
   out_1881850016715199508[156] = 0;
   out_1881850016715199508[157] = 0;
   out_1881850016715199508[158] = 0;
   out_1881850016715199508[159] = 0;
   out_1881850016715199508[160] = 0;
   out_1881850016715199508[161] = 0;
   out_1881850016715199508[162] = 0;
   out_1881850016715199508[163] = 0;
   out_1881850016715199508[164] = 0;
   out_1881850016715199508[165] = 0;
   out_1881850016715199508[166] = 0;
   out_1881850016715199508[167] = 0;
   out_1881850016715199508[168] = 0;
   out_1881850016715199508[169] = 0;
   out_1881850016715199508[170] = 0;
   out_1881850016715199508[171] = 1;
   out_1881850016715199508[172] = 0;
   out_1881850016715199508[173] = 0;
   out_1881850016715199508[174] = 0;
   out_1881850016715199508[175] = 0;
   out_1881850016715199508[176] = 0;
   out_1881850016715199508[177] = 0;
   out_1881850016715199508[178] = 0;
   out_1881850016715199508[179] = 0;
   out_1881850016715199508[180] = 0;
   out_1881850016715199508[181] = 0;
   out_1881850016715199508[182] = 0;
   out_1881850016715199508[183] = 0;
   out_1881850016715199508[184] = 0;
   out_1881850016715199508[185] = 0;
   out_1881850016715199508[186] = 0;
   out_1881850016715199508[187] = 0;
   out_1881850016715199508[188] = 0;
   out_1881850016715199508[189] = 0;
   out_1881850016715199508[190] = 1;
   out_1881850016715199508[191] = 0;
   out_1881850016715199508[192] = 0;
   out_1881850016715199508[193] = 0;
   out_1881850016715199508[194] = 0;
   out_1881850016715199508[195] = 0;
   out_1881850016715199508[196] = 0;
   out_1881850016715199508[197] = 0;
   out_1881850016715199508[198] = 0;
   out_1881850016715199508[199] = 0;
   out_1881850016715199508[200] = 0;
   out_1881850016715199508[201] = 0;
   out_1881850016715199508[202] = 0;
   out_1881850016715199508[203] = 0;
   out_1881850016715199508[204] = 0;
   out_1881850016715199508[205] = 0;
   out_1881850016715199508[206] = 0;
   out_1881850016715199508[207] = 0;
   out_1881850016715199508[208] = 0;
   out_1881850016715199508[209] = 1;
   out_1881850016715199508[210] = 0;
   out_1881850016715199508[211] = 0;
   out_1881850016715199508[212] = 0;
   out_1881850016715199508[213] = 0;
   out_1881850016715199508[214] = 0;
   out_1881850016715199508[215] = 0;
   out_1881850016715199508[216] = 0;
   out_1881850016715199508[217] = 0;
   out_1881850016715199508[218] = 0;
   out_1881850016715199508[219] = 0;
   out_1881850016715199508[220] = 0;
   out_1881850016715199508[221] = 0;
   out_1881850016715199508[222] = 0;
   out_1881850016715199508[223] = 0;
   out_1881850016715199508[224] = 0;
   out_1881850016715199508[225] = 0;
   out_1881850016715199508[226] = 0;
   out_1881850016715199508[227] = 0;
   out_1881850016715199508[228] = 1;
   out_1881850016715199508[229] = 0;
   out_1881850016715199508[230] = 0;
   out_1881850016715199508[231] = 0;
   out_1881850016715199508[232] = 0;
   out_1881850016715199508[233] = 0;
   out_1881850016715199508[234] = 0;
   out_1881850016715199508[235] = 0;
   out_1881850016715199508[236] = 0;
   out_1881850016715199508[237] = 0;
   out_1881850016715199508[238] = 0;
   out_1881850016715199508[239] = 0;
   out_1881850016715199508[240] = 0;
   out_1881850016715199508[241] = 0;
   out_1881850016715199508[242] = 0;
   out_1881850016715199508[243] = 0;
   out_1881850016715199508[244] = 0;
   out_1881850016715199508[245] = 0;
   out_1881850016715199508[246] = 0;
   out_1881850016715199508[247] = 1;
   out_1881850016715199508[248] = 0;
   out_1881850016715199508[249] = 0;
   out_1881850016715199508[250] = 0;
   out_1881850016715199508[251] = 0;
   out_1881850016715199508[252] = 0;
   out_1881850016715199508[253] = 0;
   out_1881850016715199508[254] = 0;
   out_1881850016715199508[255] = 0;
   out_1881850016715199508[256] = 0;
   out_1881850016715199508[257] = 0;
   out_1881850016715199508[258] = 0;
   out_1881850016715199508[259] = 0;
   out_1881850016715199508[260] = 0;
   out_1881850016715199508[261] = 0;
   out_1881850016715199508[262] = 0;
   out_1881850016715199508[263] = 0;
   out_1881850016715199508[264] = 0;
   out_1881850016715199508[265] = 0;
   out_1881850016715199508[266] = 1;
   out_1881850016715199508[267] = 0;
   out_1881850016715199508[268] = 0;
   out_1881850016715199508[269] = 0;
   out_1881850016715199508[270] = 0;
   out_1881850016715199508[271] = 0;
   out_1881850016715199508[272] = 0;
   out_1881850016715199508[273] = 0;
   out_1881850016715199508[274] = 0;
   out_1881850016715199508[275] = 0;
   out_1881850016715199508[276] = 0;
   out_1881850016715199508[277] = 0;
   out_1881850016715199508[278] = 0;
   out_1881850016715199508[279] = 0;
   out_1881850016715199508[280] = 0;
   out_1881850016715199508[281] = 0;
   out_1881850016715199508[282] = 0;
   out_1881850016715199508[283] = 0;
   out_1881850016715199508[284] = 0;
   out_1881850016715199508[285] = 1;
   out_1881850016715199508[286] = 0;
   out_1881850016715199508[287] = 0;
   out_1881850016715199508[288] = 0;
   out_1881850016715199508[289] = 0;
   out_1881850016715199508[290] = 0;
   out_1881850016715199508[291] = 0;
   out_1881850016715199508[292] = 0;
   out_1881850016715199508[293] = 0;
   out_1881850016715199508[294] = 0;
   out_1881850016715199508[295] = 0;
   out_1881850016715199508[296] = 0;
   out_1881850016715199508[297] = 0;
   out_1881850016715199508[298] = 0;
   out_1881850016715199508[299] = 0;
   out_1881850016715199508[300] = 0;
   out_1881850016715199508[301] = 0;
   out_1881850016715199508[302] = 0;
   out_1881850016715199508[303] = 0;
   out_1881850016715199508[304] = 1;
   out_1881850016715199508[305] = 0;
   out_1881850016715199508[306] = 0;
   out_1881850016715199508[307] = 0;
   out_1881850016715199508[308] = 0;
   out_1881850016715199508[309] = 0;
   out_1881850016715199508[310] = 0;
   out_1881850016715199508[311] = 0;
   out_1881850016715199508[312] = 0;
   out_1881850016715199508[313] = 0;
   out_1881850016715199508[314] = 0;
   out_1881850016715199508[315] = 0;
   out_1881850016715199508[316] = 0;
   out_1881850016715199508[317] = 0;
   out_1881850016715199508[318] = 0;
   out_1881850016715199508[319] = 0;
   out_1881850016715199508[320] = 0;
   out_1881850016715199508[321] = 0;
   out_1881850016715199508[322] = 0;
   out_1881850016715199508[323] = 1;
}
void h_4(double *state, double *unused, double *out_4719512161004490677) {
   out_4719512161004490677[0] = state[6] + state[9];
   out_4719512161004490677[1] = state[7] + state[10];
   out_4719512161004490677[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_231661059483900794) {
   out_231661059483900794[0] = 0;
   out_231661059483900794[1] = 0;
   out_231661059483900794[2] = 0;
   out_231661059483900794[3] = 0;
   out_231661059483900794[4] = 0;
   out_231661059483900794[5] = 0;
   out_231661059483900794[6] = 1;
   out_231661059483900794[7] = 0;
   out_231661059483900794[8] = 0;
   out_231661059483900794[9] = 1;
   out_231661059483900794[10] = 0;
   out_231661059483900794[11] = 0;
   out_231661059483900794[12] = 0;
   out_231661059483900794[13] = 0;
   out_231661059483900794[14] = 0;
   out_231661059483900794[15] = 0;
   out_231661059483900794[16] = 0;
   out_231661059483900794[17] = 0;
   out_231661059483900794[18] = 0;
   out_231661059483900794[19] = 0;
   out_231661059483900794[20] = 0;
   out_231661059483900794[21] = 0;
   out_231661059483900794[22] = 0;
   out_231661059483900794[23] = 0;
   out_231661059483900794[24] = 0;
   out_231661059483900794[25] = 1;
   out_231661059483900794[26] = 0;
   out_231661059483900794[27] = 0;
   out_231661059483900794[28] = 1;
   out_231661059483900794[29] = 0;
   out_231661059483900794[30] = 0;
   out_231661059483900794[31] = 0;
   out_231661059483900794[32] = 0;
   out_231661059483900794[33] = 0;
   out_231661059483900794[34] = 0;
   out_231661059483900794[35] = 0;
   out_231661059483900794[36] = 0;
   out_231661059483900794[37] = 0;
   out_231661059483900794[38] = 0;
   out_231661059483900794[39] = 0;
   out_231661059483900794[40] = 0;
   out_231661059483900794[41] = 0;
   out_231661059483900794[42] = 0;
   out_231661059483900794[43] = 0;
   out_231661059483900794[44] = 1;
   out_231661059483900794[45] = 0;
   out_231661059483900794[46] = 0;
   out_231661059483900794[47] = 1;
   out_231661059483900794[48] = 0;
   out_231661059483900794[49] = 0;
   out_231661059483900794[50] = 0;
   out_231661059483900794[51] = 0;
   out_231661059483900794[52] = 0;
   out_231661059483900794[53] = 0;
}
void h_10(double *state, double *unused, double *out_7531935955017829575) {
   out_7531935955017829575[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7531935955017829575[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7531935955017829575[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2577047327031932695) {
   out_2577047327031932695[0] = 0;
   out_2577047327031932695[1] = 9.8100000000000005*cos(state[1]);
   out_2577047327031932695[2] = 0;
   out_2577047327031932695[3] = 0;
   out_2577047327031932695[4] = -state[8];
   out_2577047327031932695[5] = state[7];
   out_2577047327031932695[6] = 0;
   out_2577047327031932695[7] = state[5];
   out_2577047327031932695[8] = -state[4];
   out_2577047327031932695[9] = 0;
   out_2577047327031932695[10] = 0;
   out_2577047327031932695[11] = 0;
   out_2577047327031932695[12] = 1;
   out_2577047327031932695[13] = 0;
   out_2577047327031932695[14] = 0;
   out_2577047327031932695[15] = 1;
   out_2577047327031932695[16] = 0;
   out_2577047327031932695[17] = 0;
   out_2577047327031932695[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2577047327031932695[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2577047327031932695[20] = 0;
   out_2577047327031932695[21] = state[8];
   out_2577047327031932695[22] = 0;
   out_2577047327031932695[23] = -state[6];
   out_2577047327031932695[24] = -state[5];
   out_2577047327031932695[25] = 0;
   out_2577047327031932695[26] = state[3];
   out_2577047327031932695[27] = 0;
   out_2577047327031932695[28] = 0;
   out_2577047327031932695[29] = 0;
   out_2577047327031932695[30] = 0;
   out_2577047327031932695[31] = 1;
   out_2577047327031932695[32] = 0;
   out_2577047327031932695[33] = 0;
   out_2577047327031932695[34] = 1;
   out_2577047327031932695[35] = 0;
   out_2577047327031932695[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2577047327031932695[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2577047327031932695[38] = 0;
   out_2577047327031932695[39] = -state[7];
   out_2577047327031932695[40] = state[6];
   out_2577047327031932695[41] = 0;
   out_2577047327031932695[42] = state[4];
   out_2577047327031932695[43] = -state[3];
   out_2577047327031932695[44] = 0;
   out_2577047327031932695[45] = 0;
   out_2577047327031932695[46] = 0;
   out_2577047327031932695[47] = 0;
   out_2577047327031932695[48] = 0;
   out_2577047327031932695[49] = 0;
   out_2577047327031932695[50] = 1;
   out_2577047327031932695[51] = 0;
   out_2577047327031932695[52] = 0;
   out_2577047327031932695[53] = 1;
}
void h_13(double *state, double *unused, double *out_150690856068139278) {
   out_150690856068139278[0] = state[3];
   out_150690856068139278[1] = state[4];
   out_150690856068139278[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3443934884816233595) {
   out_3443934884816233595[0] = 0;
   out_3443934884816233595[1] = 0;
   out_3443934884816233595[2] = 0;
   out_3443934884816233595[3] = 1;
   out_3443934884816233595[4] = 0;
   out_3443934884816233595[5] = 0;
   out_3443934884816233595[6] = 0;
   out_3443934884816233595[7] = 0;
   out_3443934884816233595[8] = 0;
   out_3443934884816233595[9] = 0;
   out_3443934884816233595[10] = 0;
   out_3443934884816233595[11] = 0;
   out_3443934884816233595[12] = 0;
   out_3443934884816233595[13] = 0;
   out_3443934884816233595[14] = 0;
   out_3443934884816233595[15] = 0;
   out_3443934884816233595[16] = 0;
   out_3443934884816233595[17] = 0;
   out_3443934884816233595[18] = 0;
   out_3443934884816233595[19] = 0;
   out_3443934884816233595[20] = 0;
   out_3443934884816233595[21] = 0;
   out_3443934884816233595[22] = 1;
   out_3443934884816233595[23] = 0;
   out_3443934884816233595[24] = 0;
   out_3443934884816233595[25] = 0;
   out_3443934884816233595[26] = 0;
   out_3443934884816233595[27] = 0;
   out_3443934884816233595[28] = 0;
   out_3443934884816233595[29] = 0;
   out_3443934884816233595[30] = 0;
   out_3443934884816233595[31] = 0;
   out_3443934884816233595[32] = 0;
   out_3443934884816233595[33] = 0;
   out_3443934884816233595[34] = 0;
   out_3443934884816233595[35] = 0;
   out_3443934884816233595[36] = 0;
   out_3443934884816233595[37] = 0;
   out_3443934884816233595[38] = 0;
   out_3443934884816233595[39] = 0;
   out_3443934884816233595[40] = 0;
   out_3443934884816233595[41] = 1;
   out_3443934884816233595[42] = 0;
   out_3443934884816233595[43] = 0;
   out_3443934884816233595[44] = 0;
   out_3443934884816233595[45] = 0;
   out_3443934884816233595[46] = 0;
   out_3443934884816233595[47] = 0;
   out_3443934884816233595[48] = 0;
   out_3443934884816233595[49] = 0;
   out_3443934884816233595[50] = 0;
   out_3443934884816233595[51] = 0;
   out_3443934884816233595[52] = 0;
   out_3443934884816233595[53] = 0;
}
void h_14(double *state, double *unused, double *out_815515752924115973) {
   out_815515752924115973[0] = state[6];
   out_815515752924115973[1] = state[7];
   out_815515752924115973[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2851127372811471502) {
   out_2851127372811471502[0] = 0;
   out_2851127372811471502[1] = 0;
   out_2851127372811471502[2] = 0;
   out_2851127372811471502[3] = 0;
   out_2851127372811471502[4] = 0;
   out_2851127372811471502[5] = 0;
   out_2851127372811471502[6] = 1;
   out_2851127372811471502[7] = 0;
   out_2851127372811471502[8] = 0;
   out_2851127372811471502[9] = 0;
   out_2851127372811471502[10] = 0;
   out_2851127372811471502[11] = 0;
   out_2851127372811471502[12] = 0;
   out_2851127372811471502[13] = 0;
   out_2851127372811471502[14] = 0;
   out_2851127372811471502[15] = 0;
   out_2851127372811471502[16] = 0;
   out_2851127372811471502[17] = 0;
   out_2851127372811471502[18] = 0;
   out_2851127372811471502[19] = 0;
   out_2851127372811471502[20] = 0;
   out_2851127372811471502[21] = 0;
   out_2851127372811471502[22] = 0;
   out_2851127372811471502[23] = 0;
   out_2851127372811471502[24] = 0;
   out_2851127372811471502[25] = 1;
   out_2851127372811471502[26] = 0;
   out_2851127372811471502[27] = 0;
   out_2851127372811471502[28] = 0;
   out_2851127372811471502[29] = 0;
   out_2851127372811471502[30] = 0;
   out_2851127372811471502[31] = 0;
   out_2851127372811471502[32] = 0;
   out_2851127372811471502[33] = 0;
   out_2851127372811471502[34] = 0;
   out_2851127372811471502[35] = 0;
   out_2851127372811471502[36] = 0;
   out_2851127372811471502[37] = 0;
   out_2851127372811471502[38] = 0;
   out_2851127372811471502[39] = 0;
   out_2851127372811471502[40] = 0;
   out_2851127372811471502[41] = 0;
   out_2851127372811471502[42] = 0;
   out_2851127372811471502[43] = 0;
   out_2851127372811471502[44] = 1;
   out_2851127372811471502[45] = 0;
   out_2851127372811471502[46] = 0;
   out_2851127372811471502[47] = 0;
   out_2851127372811471502[48] = 0;
   out_2851127372811471502[49] = 0;
   out_2851127372811471502[50] = 0;
   out_2851127372811471502[51] = 0;
   out_2851127372811471502[52] = 0;
   out_2851127372811471502[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_773370671703603838) {
  err_fun(nom_x, delta_x, out_773370671703603838);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8953554030078565834) {
  inv_err_fun(nom_x, true_x, out_8953554030078565834);
}
void pose_H_mod_fun(double *state, double *out_7781934983198020357) {
  H_mod_fun(state, out_7781934983198020357);
}
void pose_f_fun(double *state, double dt, double *out_4907348109818670265) {
  f_fun(state,  dt, out_4907348109818670265);
}
void pose_F_fun(double *state, double dt, double *out_1881850016715199508) {
  F_fun(state,  dt, out_1881850016715199508);
}
void pose_h_4(double *state, double *unused, double *out_4719512161004490677) {
  h_4(state, unused, out_4719512161004490677);
}
void pose_H_4(double *state, double *unused, double *out_231661059483900794) {
  H_4(state, unused, out_231661059483900794);
}
void pose_h_10(double *state, double *unused, double *out_7531935955017829575) {
  h_10(state, unused, out_7531935955017829575);
}
void pose_H_10(double *state, double *unused, double *out_2577047327031932695) {
  H_10(state, unused, out_2577047327031932695);
}
void pose_h_13(double *state, double *unused, double *out_150690856068139278) {
  h_13(state, unused, out_150690856068139278);
}
void pose_H_13(double *state, double *unused, double *out_3443934884816233595) {
  H_13(state, unused, out_3443934884816233595);
}
void pose_h_14(double *state, double *unused, double *out_815515752924115973) {
  h_14(state, unused, out_815515752924115973);
}
void pose_H_14(double *state, double *unused, double *out_2851127372811471502) {
  H_14(state, unused, out_2851127372811471502);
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
