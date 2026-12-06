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
void err_fun(double *nom_x, double *delta_x, double *out_2073371626948957855) {
   out_2073371626948957855[0] = delta_x[0] + nom_x[0];
   out_2073371626948957855[1] = delta_x[1] + nom_x[1];
   out_2073371626948957855[2] = delta_x[2] + nom_x[2];
   out_2073371626948957855[3] = delta_x[3] + nom_x[3];
   out_2073371626948957855[4] = delta_x[4] + nom_x[4];
   out_2073371626948957855[5] = delta_x[5] + nom_x[5];
   out_2073371626948957855[6] = delta_x[6] + nom_x[6];
   out_2073371626948957855[7] = delta_x[7] + nom_x[7];
   out_2073371626948957855[8] = delta_x[8] + nom_x[8];
   out_2073371626948957855[9] = delta_x[9] + nom_x[9];
   out_2073371626948957855[10] = delta_x[10] + nom_x[10];
   out_2073371626948957855[11] = delta_x[11] + nom_x[11];
   out_2073371626948957855[12] = delta_x[12] + nom_x[12];
   out_2073371626948957855[13] = delta_x[13] + nom_x[13];
   out_2073371626948957855[14] = delta_x[14] + nom_x[14];
   out_2073371626948957855[15] = delta_x[15] + nom_x[15];
   out_2073371626948957855[16] = delta_x[16] + nom_x[16];
   out_2073371626948957855[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3644757065270032966) {
   out_3644757065270032966[0] = -nom_x[0] + true_x[0];
   out_3644757065270032966[1] = -nom_x[1] + true_x[1];
   out_3644757065270032966[2] = -nom_x[2] + true_x[2];
   out_3644757065270032966[3] = -nom_x[3] + true_x[3];
   out_3644757065270032966[4] = -nom_x[4] + true_x[4];
   out_3644757065270032966[5] = -nom_x[5] + true_x[5];
   out_3644757065270032966[6] = -nom_x[6] + true_x[6];
   out_3644757065270032966[7] = -nom_x[7] + true_x[7];
   out_3644757065270032966[8] = -nom_x[8] + true_x[8];
   out_3644757065270032966[9] = -nom_x[9] + true_x[9];
   out_3644757065270032966[10] = -nom_x[10] + true_x[10];
   out_3644757065270032966[11] = -nom_x[11] + true_x[11];
   out_3644757065270032966[12] = -nom_x[12] + true_x[12];
   out_3644757065270032966[13] = -nom_x[13] + true_x[13];
   out_3644757065270032966[14] = -nom_x[14] + true_x[14];
   out_3644757065270032966[15] = -nom_x[15] + true_x[15];
   out_3644757065270032966[16] = -nom_x[16] + true_x[16];
   out_3644757065270032966[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_7460425097286215429) {
   out_7460425097286215429[0] = 1.0;
   out_7460425097286215429[1] = 0.0;
   out_7460425097286215429[2] = 0.0;
   out_7460425097286215429[3] = 0.0;
   out_7460425097286215429[4] = 0.0;
   out_7460425097286215429[5] = 0.0;
   out_7460425097286215429[6] = 0.0;
   out_7460425097286215429[7] = 0.0;
   out_7460425097286215429[8] = 0.0;
   out_7460425097286215429[9] = 0.0;
   out_7460425097286215429[10] = 0.0;
   out_7460425097286215429[11] = 0.0;
   out_7460425097286215429[12] = 0.0;
   out_7460425097286215429[13] = 0.0;
   out_7460425097286215429[14] = 0.0;
   out_7460425097286215429[15] = 0.0;
   out_7460425097286215429[16] = 0.0;
   out_7460425097286215429[17] = 0.0;
   out_7460425097286215429[18] = 0.0;
   out_7460425097286215429[19] = 1.0;
   out_7460425097286215429[20] = 0.0;
   out_7460425097286215429[21] = 0.0;
   out_7460425097286215429[22] = 0.0;
   out_7460425097286215429[23] = 0.0;
   out_7460425097286215429[24] = 0.0;
   out_7460425097286215429[25] = 0.0;
   out_7460425097286215429[26] = 0.0;
   out_7460425097286215429[27] = 0.0;
   out_7460425097286215429[28] = 0.0;
   out_7460425097286215429[29] = 0.0;
   out_7460425097286215429[30] = 0.0;
   out_7460425097286215429[31] = 0.0;
   out_7460425097286215429[32] = 0.0;
   out_7460425097286215429[33] = 0.0;
   out_7460425097286215429[34] = 0.0;
   out_7460425097286215429[35] = 0.0;
   out_7460425097286215429[36] = 0.0;
   out_7460425097286215429[37] = 0.0;
   out_7460425097286215429[38] = 1.0;
   out_7460425097286215429[39] = 0.0;
   out_7460425097286215429[40] = 0.0;
   out_7460425097286215429[41] = 0.0;
   out_7460425097286215429[42] = 0.0;
   out_7460425097286215429[43] = 0.0;
   out_7460425097286215429[44] = 0.0;
   out_7460425097286215429[45] = 0.0;
   out_7460425097286215429[46] = 0.0;
   out_7460425097286215429[47] = 0.0;
   out_7460425097286215429[48] = 0.0;
   out_7460425097286215429[49] = 0.0;
   out_7460425097286215429[50] = 0.0;
   out_7460425097286215429[51] = 0.0;
   out_7460425097286215429[52] = 0.0;
   out_7460425097286215429[53] = 0.0;
   out_7460425097286215429[54] = 0.0;
   out_7460425097286215429[55] = 0.0;
   out_7460425097286215429[56] = 0.0;
   out_7460425097286215429[57] = 1.0;
   out_7460425097286215429[58] = 0.0;
   out_7460425097286215429[59] = 0.0;
   out_7460425097286215429[60] = 0.0;
   out_7460425097286215429[61] = 0.0;
   out_7460425097286215429[62] = 0.0;
   out_7460425097286215429[63] = 0.0;
   out_7460425097286215429[64] = 0.0;
   out_7460425097286215429[65] = 0.0;
   out_7460425097286215429[66] = 0.0;
   out_7460425097286215429[67] = 0.0;
   out_7460425097286215429[68] = 0.0;
   out_7460425097286215429[69] = 0.0;
   out_7460425097286215429[70] = 0.0;
   out_7460425097286215429[71] = 0.0;
   out_7460425097286215429[72] = 0.0;
   out_7460425097286215429[73] = 0.0;
   out_7460425097286215429[74] = 0.0;
   out_7460425097286215429[75] = 0.0;
   out_7460425097286215429[76] = 1.0;
   out_7460425097286215429[77] = 0.0;
   out_7460425097286215429[78] = 0.0;
   out_7460425097286215429[79] = 0.0;
   out_7460425097286215429[80] = 0.0;
   out_7460425097286215429[81] = 0.0;
   out_7460425097286215429[82] = 0.0;
   out_7460425097286215429[83] = 0.0;
   out_7460425097286215429[84] = 0.0;
   out_7460425097286215429[85] = 0.0;
   out_7460425097286215429[86] = 0.0;
   out_7460425097286215429[87] = 0.0;
   out_7460425097286215429[88] = 0.0;
   out_7460425097286215429[89] = 0.0;
   out_7460425097286215429[90] = 0.0;
   out_7460425097286215429[91] = 0.0;
   out_7460425097286215429[92] = 0.0;
   out_7460425097286215429[93] = 0.0;
   out_7460425097286215429[94] = 0.0;
   out_7460425097286215429[95] = 1.0;
   out_7460425097286215429[96] = 0.0;
   out_7460425097286215429[97] = 0.0;
   out_7460425097286215429[98] = 0.0;
   out_7460425097286215429[99] = 0.0;
   out_7460425097286215429[100] = 0.0;
   out_7460425097286215429[101] = 0.0;
   out_7460425097286215429[102] = 0.0;
   out_7460425097286215429[103] = 0.0;
   out_7460425097286215429[104] = 0.0;
   out_7460425097286215429[105] = 0.0;
   out_7460425097286215429[106] = 0.0;
   out_7460425097286215429[107] = 0.0;
   out_7460425097286215429[108] = 0.0;
   out_7460425097286215429[109] = 0.0;
   out_7460425097286215429[110] = 0.0;
   out_7460425097286215429[111] = 0.0;
   out_7460425097286215429[112] = 0.0;
   out_7460425097286215429[113] = 0.0;
   out_7460425097286215429[114] = 1.0;
   out_7460425097286215429[115] = 0.0;
   out_7460425097286215429[116] = 0.0;
   out_7460425097286215429[117] = 0.0;
   out_7460425097286215429[118] = 0.0;
   out_7460425097286215429[119] = 0.0;
   out_7460425097286215429[120] = 0.0;
   out_7460425097286215429[121] = 0.0;
   out_7460425097286215429[122] = 0.0;
   out_7460425097286215429[123] = 0.0;
   out_7460425097286215429[124] = 0.0;
   out_7460425097286215429[125] = 0.0;
   out_7460425097286215429[126] = 0.0;
   out_7460425097286215429[127] = 0.0;
   out_7460425097286215429[128] = 0.0;
   out_7460425097286215429[129] = 0.0;
   out_7460425097286215429[130] = 0.0;
   out_7460425097286215429[131] = 0.0;
   out_7460425097286215429[132] = 0.0;
   out_7460425097286215429[133] = 1.0;
   out_7460425097286215429[134] = 0.0;
   out_7460425097286215429[135] = 0.0;
   out_7460425097286215429[136] = 0.0;
   out_7460425097286215429[137] = 0.0;
   out_7460425097286215429[138] = 0.0;
   out_7460425097286215429[139] = 0.0;
   out_7460425097286215429[140] = 0.0;
   out_7460425097286215429[141] = 0.0;
   out_7460425097286215429[142] = 0.0;
   out_7460425097286215429[143] = 0.0;
   out_7460425097286215429[144] = 0.0;
   out_7460425097286215429[145] = 0.0;
   out_7460425097286215429[146] = 0.0;
   out_7460425097286215429[147] = 0.0;
   out_7460425097286215429[148] = 0.0;
   out_7460425097286215429[149] = 0.0;
   out_7460425097286215429[150] = 0.0;
   out_7460425097286215429[151] = 0.0;
   out_7460425097286215429[152] = 1.0;
   out_7460425097286215429[153] = 0.0;
   out_7460425097286215429[154] = 0.0;
   out_7460425097286215429[155] = 0.0;
   out_7460425097286215429[156] = 0.0;
   out_7460425097286215429[157] = 0.0;
   out_7460425097286215429[158] = 0.0;
   out_7460425097286215429[159] = 0.0;
   out_7460425097286215429[160] = 0.0;
   out_7460425097286215429[161] = 0.0;
   out_7460425097286215429[162] = 0.0;
   out_7460425097286215429[163] = 0.0;
   out_7460425097286215429[164] = 0.0;
   out_7460425097286215429[165] = 0.0;
   out_7460425097286215429[166] = 0.0;
   out_7460425097286215429[167] = 0.0;
   out_7460425097286215429[168] = 0.0;
   out_7460425097286215429[169] = 0.0;
   out_7460425097286215429[170] = 0.0;
   out_7460425097286215429[171] = 1.0;
   out_7460425097286215429[172] = 0.0;
   out_7460425097286215429[173] = 0.0;
   out_7460425097286215429[174] = 0.0;
   out_7460425097286215429[175] = 0.0;
   out_7460425097286215429[176] = 0.0;
   out_7460425097286215429[177] = 0.0;
   out_7460425097286215429[178] = 0.0;
   out_7460425097286215429[179] = 0.0;
   out_7460425097286215429[180] = 0.0;
   out_7460425097286215429[181] = 0.0;
   out_7460425097286215429[182] = 0.0;
   out_7460425097286215429[183] = 0.0;
   out_7460425097286215429[184] = 0.0;
   out_7460425097286215429[185] = 0.0;
   out_7460425097286215429[186] = 0.0;
   out_7460425097286215429[187] = 0.0;
   out_7460425097286215429[188] = 0.0;
   out_7460425097286215429[189] = 0.0;
   out_7460425097286215429[190] = 1.0;
   out_7460425097286215429[191] = 0.0;
   out_7460425097286215429[192] = 0.0;
   out_7460425097286215429[193] = 0.0;
   out_7460425097286215429[194] = 0.0;
   out_7460425097286215429[195] = 0.0;
   out_7460425097286215429[196] = 0.0;
   out_7460425097286215429[197] = 0.0;
   out_7460425097286215429[198] = 0.0;
   out_7460425097286215429[199] = 0.0;
   out_7460425097286215429[200] = 0.0;
   out_7460425097286215429[201] = 0.0;
   out_7460425097286215429[202] = 0.0;
   out_7460425097286215429[203] = 0.0;
   out_7460425097286215429[204] = 0.0;
   out_7460425097286215429[205] = 0.0;
   out_7460425097286215429[206] = 0.0;
   out_7460425097286215429[207] = 0.0;
   out_7460425097286215429[208] = 0.0;
   out_7460425097286215429[209] = 1.0;
   out_7460425097286215429[210] = 0.0;
   out_7460425097286215429[211] = 0.0;
   out_7460425097286215429[212] = 0.0;
   out_7460425097286215429[213] = 0.0;
   out_7460425097286215429[214] = 0.0;
   out_7460425097286215429[215] = 0.0;
   out_7460425097286215429[216] = 0.0;
   out_7460425097286215429[217] = 0.0;
   out_7460425097286215429[218] = 0.0;
   out_7460425097286215429[219] = 0.0;
   out_7460425097286215429[220] = 0.0;
   out_7460425097286215429[221] = 0.0;
   out_7460425097286215429[222] = 0.0;
   out_7460425097286215429[223] = 0.0;
   out_7460425097286215429[224] = 0.0;
   out_7460425097286215429[225] = 0.0;
   out_7460425097286215429[226] = 0.0;
   out_7460425097286215429[227] = 0.0;
   out_7460425097286215429[228] = 1.0;
   out_7460425097286215429[229] = 0.0;
   out_7460425097286215429[230] = 0.0;
   out_7460425097286215429[231] = 0.0;
   out_7460425097286215429[232] = 0.0;
   out_7460425097286215429[233] = 0.0;
   out_7460425097286215429[234] = 0.0;
   out_7460425097286215429[235] = 0.0;
   out_7460425097286215429[236] = 0.0;
   out_7460425097286215429[237] = 0.0;
   out_7460425097286215429[238] = 0.0;
   out_7460425097286215429[239] = 0.0;
   out_7460425097286215429[240] = 0.0;
   out_7460425097286215429[241] = 0.0;
   out_7460425097286215429[242] = 0.0;
   out_7460425097286215429[243] = 0.0;
   out_7460425097286215429[244] = 0.0;
   out_7460425097286215429[245] = 0.0;
   out_7460425097286215429[246] = 0.0;
   out_7460425097286215429[247] = 1.0;
   out_7460425097286215429[248] = 0.0;
   out_7460425097286215429[249] = 0.0;
   out_7460425097286215429[250] = 0.0;
   out_7460425097286215429[251] = 0.0;
   out_7460425097286215429[252] = 0.0;
   out_7460425097286215429[253] = 0.0;
   out_7460425097286215429[254] = 0.0;
   out_7460425097286215429[255] = 0.0;
   out_7460425097286215429[256] = 0.0;
   out_7460425097286215429[257] = 0.0;
   out_7460425097286215429[258] = 0.0;
   out_7460425097286215429[259] = 0.0;
   out_7460425097286215429[260] = 0.0;
   out_7460425097286215429[261] = 0.0;
   out_7460425097286215429[262] = 0.0;
   out_7460425097286215429[263] = 0.0;
   out_7460425097286215429[264] = 0.0;
   out_7460425097286215429[265] = 0.0;
   out_7460425097286215429[266] = 1.0;
   out_7460425097286215429[267] = 0.0;
   out_7460425097286215429[268] = 0.0;
   out_7460425097286215429[269] = 0.0;
   out_7460425097286215429[270] = 0.0;
   out_7460425097286215429[271] = 0.0;
   out_7460425097286215429[272] = 0.0;
   out_7460425097286215429[273] = 0.0;
   out_7460425097286215429[274] = 0.0;
   out_7460425097286215429[275] = 0.0;
   out_7460425097286215429[276] = 0.0;
   out_7460425097286215429[277] = 0.0;
   out_7460425097286215429[278] = 0.0;
   out_7460425097286215429[279] = 0.0;
   out_7460425097286215429[280] = 0.0;
   out_7460425097286215429[281] = 0.0;
   out_7460425097286215429[282] = 0.0;
   out_7460425097286215429[283] = 0.0;
   out_7460425097286215429[284] = 0.0;
   out_7460425097286215429[285] = 1.0;
   out_7460425097286215429[286] = 0.0;
   out_7460425097286215429[287] = 0.0;
   out_7460425097286215429[288] = 0.0;
   out_7460425097286215429[289] = 0.0;
   out_7460425097286215429[290] = 0.0;
   out_7460425097286215429[291] = 0.0;
   out_7460425097286215429[292] = 0.0;
   out_7460425097286215429[293] = 0.0;
   out_7460425097286215429[294] = 0.0;
   out_7460425097286215429[295] = 0.0;
   out_7460425097286215429[296] = 0.0;
   out_7460425097286215429[297] = 0.0;
   out_7460425097286215429[298] = 0.0;
   out_7460425097286215429[299] = 0.0;
   out_7460425097286215429[300] = 0.0;
   out_7460425097286215429[301] = 0.0;
   out_7460425097286215429[302] = 0.0;
   out_7460425097286215429[303] = 0.0;
   out_7460425097286215429[304] = 1.0;
   out_7460425097286215429[305] = 0.0;
   out_7460425097286215429[306] = 0.0;
   out_7460425097286215429[307] = 0.0;
   out_7460425097286215429[308] = 0.0;
   out_7460425097286215429[309] = 0.0;
   out_7460425097286215429[310] = 0.0;
   out_7460425097286215429[311] = 0.0;
   out_7460425097286215429[312] = 0.0;
   out_7460425097286215429[313] = 0.0;
   out_7460425097286215429[314] = 0.0;
   out_7460425097286215429[315] = 0.0;
   out_7460425097286215429[316] = 0.0;
   out_7460425097286215429[317] = 0.0;
   out_7460425097286215429[318] = 0.0;
   out_7460425097286215429[319] = 0.0;
   out_7460425097286215429[320] = 0.0;
   out_7460425097286215429[321] = 0.0;
   out_7460425097286215429[322] = 0.0;
   out_7460425097286215429[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_1134252718308190404) {
   out_1134252718308190404[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_1134252718308190404[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_1134252718308190404[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_1134252718308190404[3] = dt*state[12] + state[3];
   out_1134252718308190404[4] = dt*state[13] + state[4];
   out_1134252718308190404[5] = dt*state[14] + state[5];
   out_1134252718308190404[6] = state[6];
   out_1134252718308190404[7] = state[7];
   out_1134252718308190404[8] = state[8];
   out_1134252718308190404[9] = state[9];
   out_1134252718308190404[10] = state[10];
   out_1134252718308190404[11] = state[11];
   out_1134252718308190404[12] = state[12];
   out_1134252718308190404[13] = state[13];
   out_1134252718308190404[14] = state[14];
   out_1134252718308190404[15] = state[15];
   out_1134252718308190404[16] = state[16];
   out_1134252718308190404[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5487297800660641302) {
   out_5487297800660641302[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5487297800660641302[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5487297800660641302[2] = 0;
   out_5487297800660641302[3] = 0;
   out_5487297800660641302[4] = 0;
   out_5487297800660641302[5] = 0;
   out_5487297800660641302[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5487297800660641302[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5487297800660641302[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5487297800660641302[9] = 0;
   out_5487297800660641302[10] = 0;
   out_5487297800660641302[11] = 0;
   out_5487297800660641302[12] = 0;
   out_5487297800660641302[13] = 0;
   out_5487297800660641302[14] = 0;
   out_5487297800660641302[15] = 0;
   out_5487297800660641302[16] = 0;
   out_5487297800660641302[17] = 0;
   out_5487297800660641302[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5487297800660641302[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5487297800660641302[20] = 0;
   out_5487297800660641302[21] = 0;
   out_5487297800660641302[22] = 0;
   out_5487297800660641302[23] = 0;
   out_5487297800660641302[24] = 0;
   out_5487297800660641302[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5487297800660641302[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5487297800660641302[27] = 0;
   out_5487297800660641302[28] = 0;
   out_5487297800660641302[29] = 0;
   out_5487297800660641302[30] = 0;
   out_5487297800660641302[31] = 0;
   out_5487297800660641302[32] = 0;
   out_5487297800660641302[33] = 0;
   out_5487297800660641302[34] = 0;
   out_5487297800660641302[35] = 0;
   out_5487297800660641302[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5487297800660641302[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5487297800660641302[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5487297800660641302[39] = 0;
   out_5487297800660641302[40] = 0;
   out_5487297800660641302[41] = 0;
   out_5487297800660641302[42] = 0;
   out_5487297800660641302[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5487297800660641302[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5487297800660641302[45] = 0;
   out_5487297800660641302[46] = 0;
   out_5487297800660641302[47] = 0;
   out_5487297800660641302[48] = 0;
   out_5487297800660641302[49] = 0;
   out_5487297800660641302[50] = 0;
   out_5487297800660641302[51] = 0;
   out_5487297800660641302[52] = 0;
   out_5487297800660641302[53] = 0;
   out_5487297800660641302[54] = 0;
   out_5487297800660641302[55] = 0;
   out_5487297800660641302[56] = 0;
   out_5487297800660641302[57] = 1;
   out_5487297800660641302[58] = 0;
   out_5487297800660641302[59] = 0;
   out_5487297800660641302[60] = 0;
   out_5487297800660641302[61] = 0;
   out_5487297800660641302[62] = 0;
   out_5487297800660641302[63] = 0;
   out_5487297800660641302[64] = 0;
   out_5487297800660641302[65] = 0;
   out_5487297800660641302[66] = dt;
   out_5487297800660641302[67] = 0;
   out_5487297800660641302[68] = 0;
   out_5487297800660641302[69] = 0;
   out_5487297800660641302[70] = 0;
   out_5487297800660641302[71] = 0;
   out_5487297800660641302[72] = 0;
   out_5487297800660641302[73] = 0;
   out_5487297800660641302[74] = 0;
   out_5487297800660641302[75] = 0;
   out_5487297800660641302[76] = 1;
   out_5487297800660641302[77] = 0;
   out_5487297800660641302[78] = 0;
   out_5487297800660641302[79] = 0;
   out_5487297800660641302[80] = 0;
   out_5487297800660641302[81] = 0;
   out_5487297800660641302[82] = 0;
   out_5487297800660641302[83] = 0;
   out_5487297800660641302[84] = 0;
   out_5487297800660641302[85] = dt;
   out_5487297800660641302[86] = 0;
   out_5487297800660641302[87] = 0;
   out_5487297800660641302[88] = 0;
   out_5487297800660641302[89] = 0;
   out_5487297800660641302[90] = 0;
   out_5487297800660641302[91] = 0;
   out_5487297800660641302[92] = 0;
   out_5487297800660641302[93] = 0;
   out_5487297800660641302[94] = 0;
   out_5487297800660641302[95] = 1;
   out_5487297800660641302[96] = 0;
   out_5487297800660641302[97] = 0;
   out_5487297800660641302[98] = 0;
   out_5487297800660641302[99] = 0;
   out_5487297800660641302[100] = 0;
   out_5487297800660641302[101] = 0;
   out_5487297800660641302[102] = 0;
   out_5487297800660641302[103] = 0;
   out_5487297800660641302[104] = dt;
   out_5487297800660641302[105] = 0;
   out_5487297800660641302[106] = 0;
   out_5487297800660641302[107] = 0;
   out_5487297800660641302[108] = 0;
   out_5487297800660641302[109] = 0;
   out_5487297800660641302[110] = 0;
   out_5487297800660641302[111] = 0;
   out_5487297800660641302[112] = 0;
   out_5487297800660641302[113] = 0;
   out_5487297800660641302[114] = 1;
   out_5487297800660641302[115] = 0;
   out_5487297800660641302[116] = 0;
   out_5487297800660641302[117] = 0;
   out_5487297800660641302[118] = 0;
   out_5487297800660641302[119] = 0;
   out_5487297800660641302[120] = 0;
   out_5487297800660641302[121] = 0;
   out_5487297800660641302[122] = 0;
   out_5487297800660641302[123] = 0;
   out_5487297800660641302[124] = 0;
   out_5487297800660641302[125] = 0;
   out_5487297800660641302[126] = 0;
   out_5487297800660641302[127] = 0;
   out_5487297800660641302[128] = 0;
   out_5487297800660641302[129] = 0;
   out_5487297800660641302[130] = 0;
   out_5487297800660641302[131] = 0;
   out_5487297800660641302[132] = 0;
   out_5487297800660641302[133] = 1;
   out_5487297800660641302[134] = 0;
   out_5487297800660641302[135] = 0;
   out_5487297800660641302[136] = 0;
   out_5487297800660641302[137] = 0;
   out_5487297800660641302[138] = 0;
   out_5487297800660641302[139] = 0;
   out_5487297800660641302[140] = 0;
   out_5487297800660641302[141] = 0;
   out_5487297800660641302[142] = 0;
   out_5487297800660641302[143] = 0;
   out_5487297800660641302[144] = 0;
   out_5487297800660641302[145] = 0;
   out_5487297800660641302[146] = 0;
   out_5487297800660641302[147] = 0;
   out_5487297800660641302[148] = 0;
   out_5487297800660641302[149] = 0;
   out_5487297800660641302[150] = 0;
   out_5487297800660641302[151] = 0;
   out_5487297800660641302[152] = 1;
   out_5487297800660641302[153] = 0;
   out_5487297800660641302[154] = 0;
   out_5487297800660641302[155] = 0;
   out_5487297800660641302[156] = 0;
   out_5487297800660641302[157] = 0;
   out_5487297800660641302[158] = 0;
   out_5487297800660641302[159] = 0;
   out_5487297800660641302[160] = 0;
   out_5487297800660641302[161] = 0;
   out_5487297800660641302[162] = 0;
   out_5487297800660641302[163] = 0;
   out_5487297800660641302[164] = 0;
   out_5487297800660641302[165] = 0;
   out_5487297800660641302[166] = 0;
   out_5487297800660641302[167] = 0;
   out_5487297800660641302[168] = 0;
   out_5487297800660641302[169] = 0;
   out_5487297800660641302[170] = 0;
   out_5487297800660641302[171] = 1;
   out_5487297800660641302[172] = 0;
   out_5487297800660641302[173] = 0;
   out_5487297800660641302[174] = 0;
   out_5487297800660641302[175] = 0;
   out_5487297800660641302[176] = 0;
   out_5487297800660641302[177] = 0;
   out_5487297800660641302[178] = 0;
   out_5487297800660641302[179] = 0;
   out_5487297800660641302[180] = 0;
   out_5487297800660641302[181] = 0;
   out_5487297800660641302[182] = 0;
   out_5487297800660641302[183] = 0;
   out_5487297800660641302[184] = 0;
   out_5487297800660641302[185] = 0;
   out_5487297800660641302[186] = 0;
   out_5487297800660641302[187] = 0;
   out_5487297800660641302[188] = 0;
   out_5487297800660641302[189] = 0;
   out_5487297800660641302[190] = 1;
   out_5487297800660641302[191] = 0;
   out_5487297800660641302[192] = 0;
   out_5487297800660641302[193] = 0;
   out_5487297800660641302[194] = 0;
   out_5487297800660641302[195] = 0;
   out_5487297800660641302[196] = 0;
   out_5487297800660641302[197] = 0;
   out_5487297800660641302[198] = 0;
   out_5487297800660641302[199] = 0;
   out_5487297800660641302[200] = 0;
   out_5487297800660641302[201] = 0;
   out_5487297800660641302[202] = 0;
   out_5487297800660641302[203] = 0;
   out_5487297800660641302[204] = 0;
   out_5487297800660641302[205] = 0;
   out_5487297800660641302[206] = 0;
   out_5487297800660641302[207] = 0;
   out_5487297800660641302[208] = 0;
   out_5487297800660641302[209] = 1;
   out_5487297800660641302[210] = 0;
   out_5487297800660641302[211] = 0;
   out_5487297800660641302[212] = 0;
   out_5487297800660641302[213] = 0;
   out_5487297800660641302[214] = 0;
   out_5487297800660641302[215] = 0;
   out_5487297800660641302[216] = 0;
   out_5487297800660641302[217] = 0;
   out_5487297800660641302[218] = 0;
   out_5487297800660641302[219] = 0;
   out_5487297800660641302[220] = 0;
   out_5487297800660641302[221] = 0;
   out_5487297800660641302[222] = 0;
   out_5487297800660641302[223] = 0;
   out_5487297800660641302[224] = 0;
   out_5487297800660641302[225] = 0;
   out_5487297800660641302[226] = 0;
   out_5487297800660641302[227] = 0;
   out_5487297800660641302[228] = 1;
   out_5487297800660641302[229] = 0;
   out_5487297800660641302[230] = 0;
   out_5487297800660641302[231] = 0;
   out_5487297800660641302[232] = 0;
   out_5487297800660641302[233] = 0;
   out_5487297800660641302[234] = 0;
   out_5487297800660641302[235] = 0;
   out_5487297800660641302[236] = 0;
   out_5487297800660641302[237] = 0;
   out_5487297800660641302[238] = 0;
   out_5487297800660641302[239] = 0;
   out_5487297800660641302[240] = 0;
   out_5487297800660641302[241] = 0;
   out_5487297800660641302[242] = 0;
   out_5487297800660641302[243] = 0;
   out_5487297800660641302[244] = 0;
   out_5487297800660641302[245] = 0;
   out_5487297800660641302[246] = 0;
   out_5487297800660641302[247] = 1;
   out_5487297800660641302[248] = 0;
   out_5487297800660641302[249] = 0;
   out_5487297800660641302[250] = 0;
   out_5487297800660641302[251] = 0;
   out_5487297800660641302[252] = 0;
   out_5487297800660641302[253] = 0;
   out_5487297800660641302[254] = 0;
   out_5487297800660641302[255] = 0;
   out_5487297800660641302[256] = 0;
   out_5487297800660641302[257] = 0;
   out_5487297800660641302[258] = 0;
   out_5487297800660641302[259] = 0;
   out_5487297800660641302[260] = 0;
   out_5487297800660641302[261] = 0;
   out_5487297800660641302[262] = 0;
   out_5487297800660641302[263] = 0;
   out_5487297800660641302[264] = 0;
   out_5487297800660641302[265] = 0;
   out_5487297800660641302[266] = 1;
   out_5487297800660641302[267] = 0;
   out_5487297800660641302[268] = 0;
   out_5487297800660641302[269] = 0;
   out_5487297800660641302[270] = 0;
   out_5487297800660641302[271] = 0;
   out_5487297800660641302[272] = 0;
   out_5487297800660641302[273] = 0;
   out_5487297800660641302[274] = 0;
   out_5487297800660641302[275] = 0;
   out_5487297800660641302[276] = 0;
   out_5487297800660641302[277] = 0;
   out_5487297800660641302[278] = 0;
   out_5487297800660641302[279] = 0;
   out_5487297800660641302[280] = 0;
   out_5487297800660641302[281] = 0;
   out_5487297800660641302[282] = 0;
   out_5487297800660641302[283] = 0;
   out_5487297800660641302[284] = 0;
   out_5487297800660641302[285] = 1;
   out_5487297800660641302[286] = 0;
   out_5487297800660641302[287] = 0;
   out_5487297800660641302[288] = 0;
   out_5487297800660641302[289] = 0;
   out_5487297800660641302[290] = 0;
   out_5487297800660641302[291] = 0;
   out_5487297800660641302[292] = 0;
   out_5487297800660641302[293] = 0;
   out_5487297800660641302[294] = 0;
   out_5487297800660641302[295] = 0;
   out_5487297800660641302[296] = 0;
   out_5487297800660641302[297] = 0;
   out_5487297800660641302[298] = 0;
   out_5487297800660641302[299] = 0;
   out_5487297800660641302[300] = 0;
   out_5487297800660641302[301] = 0;
   out_5487297800660641302[302] = 0;
   out_5487297800660641302[303] = 0;
   out_5487297800660641302[304] = 1;
   out_5487297800660641302[305] = 0;
   out_5487297800660641302[306] = 0;
   out_5487297800660641302[307] = 0;
   out_5487297800660641302[308] = 0;
   out_5487297800660641302[309] = 0;
   out_5487297800660641302[310] = 0;
   out_5487297800660641302[311] = 0;
   out_5487297800660641302[312] = 0;
   out_5487297800660641302[313] = 0;
   out_5487297800660641302[314] = 0;
   out_5487297800660641302[315] = 0;
   out_5487297800660641302[316] = 0;
   out_5487297800660641302[317] = 0;
   out_5487297800660641302[318] = 0;
   out_5487297800660641302[319] = 0;
   out_5487297800660641302[320] = 0;
   out_5487297800660641302[321] = 0;
   out_5487297800660641302[322] = 0;
   out_5487297800660641302[323] = 1;
}
void h_4(double *state, double *unused, double *out_3652257176192454498) {
   out_3652257176192454498[0] = state[6] + state[9];
   out_3652257176192454498[1] = state[7] + state[10];
   out_3652257176192454498[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8658372579169113533) {
   out_8658372579169113533[0] = 0;
   out_8658372579169113533[1] = 0;
   out_8658372579169113533[2] = 0;
   out_8658372579169113533[3] = 0;
   out_8658372579169113533[4] = 0;
   out_8658372579169113533[5] = 0;
   out_8658372579169113533[6] = 1;
   out_8658372579169113533[7] = 0;
   out_8658372579169113533[8] = 0;
   out_8658372579169113533[9] = 1;
   out_8658372579169113533[10] = 0;
   out_8658372579169113533[11] = 0;
   out_8658372579169113533[12] = 0;
   out_8658372579169113533[13] = 0;
   out_8658372579169113533[14] = 0;
   out_8658372579169113533[15] = 0;
   out_8658372579169113533[16] = 0;
   out_8658372579169113533[17] = 0;
   out_8658372579169113533[18] = 0;
   out_8658372579169113533[19] = 0;
   out_8658372579169113533[20] = 0;
   out_8658372579169113533[21] = 0;
   out_8658372579169113533[22] = 0;
   out_8658372579169113533[23] = 0;
   out_8658372579169113533[24] = 0;
   out_8658372579169113533[25] = 1;
   out_8658372579169113533[26] = 0;
   out_8658372579169113533[27] = 0;
   out_8658372579169113533[28] = 1;
   out_8658372579169113533[29] = 0;
   out_8658372579169113533[30] = 0;
   out_8658372579169113533[31] = 0;
   out_8658372579169113533[32] = 0;
   out_8658372579169113533[33] = 0;
   out_8658372579169113533[34] = 0;
   out_8658372579169113533[35] = 0;
   out_8658372579169113533[36] = 0;
   out_8658372579169113533[37] = 0;
   out_8658372579169113533[38] = 0;
   out_8658372579169113533[39] = 0;
   out_8658372579169113533[40] = 0;
   out_8658372579169113533[41] = 0;
   out_8658372579169113533[42] = 0;
   out_8658372579169113533[43] = 0;
   out_8658372579169113533[44] = 1;
   out_8658372579169113533[45] = 0;
   out_8658372579169113533[46] = 0;
   out_8658372579169113533[47] = 1;
   out_8658372579169113533[48] = 0;
   out_8658372579169113533[49] = 0;
   out_8658372579169113533[50] = 0;
   out_8658372579169113533[51] = 0;
   out_8658372579169113533[52] = 0;
   out_8658372579169113533[53] = 0;
}
void h_10(double *state, double *unused, double *out_2149174133964093768) {
   out_2149174133964093768[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_2149174133964093768[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_2149174133964093768[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_13221547140545076) {
   out_13221547140545076[0] = 0;
   out_13221547140545076[1] = 9.8100000000000005*cos(state[1]);
   out_13221547140545076[2] = 0;
   out_13221547140545076[3] = 0;
   out_13221547140545076[4] = -state[8];
   out_13221547140545076[5] = state[7];
   out_13221547140545076[6] = 0;
   out_13221547140545076[7] = state[5];
   out_13221547140545076[8] = -state[4];
   out_13221547140545076[9] = 0;
   out_13221547140545076[10] = 0;
   out_13221547140545076[11] = 0;
   out_13221547140545076[12] = 1;
   out_13221547140545076[13] = 0;
   out_13221547140545076[14] = 0;
   out_13221547140545076[15] = 1;
   out_13221547140545076[16] = 0;
   out_13221547140545076[17] = 0;
   out_13221547140545076[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_13221547140545076[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_13221547140545076[20] = 0;
   out_13221547140545076[21] = state[8];
   out_13221547140545076[22] = 0;
   out_13221547140545076[23] = -state[6];
   out_13221547140545076[24] = -state[5];
   out_13221547140545076[25] = 0;
   out_13221547140545076[26] = state[3];
   out_13221547140545076[27] = 0;
   out_13221547140545076[28] = 0;
   out_13221547140545076[29] = 0;
   out_13221547140545076[30] = 0;
   out_13221547140545076[31] = 1;
   out_13221547140545076[32] = 0;
   out_13221547140545076[33] = 0;
   out_13221547140545076[34] = 1;
   out_13221547140545076[35] = 0;
   out_13221547140545076[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_13221547140545076[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_13221547140545076[38] = 0;
   out_13221547140545076[39] = -state[7];
   out_13221547140545076[40] = state[6];
   out_13221547140545076[41] = 0;
   out_13221547140545076[42] = state[4];
   out_13221547140545076[43] = -state[3];
   out_13221547140545076[44] = 0;
   out_13221547140545076[45] = 0;
   out_13221547140545076[46] = 0;
   out_13221547140545076[47] = 0;
   out_13221547140545076[48] = 0;
   out_13221547140545076[49] = 0;
   out_13221547140545076[50] = 1;
   out_13221547140545076[51] = 0;
   out_13221547140545076[52] = 0;
   out_13221547140545076[53] = 1;
}
void h_13(double *state, double *unused, double *out_1226801577664685732) {
   out_1226801577664685732[0] = state[3];
   out_1226801577664685732[1] = state[4];
   out_1226801577664685732[2] = state[5];
}
void H_13(double *state, double *unused, double *out_2177740286223737154) {
   out_2177740286223737154[0] = 0;
   out_2177740286223737154[1] = 0;
   out_2177740286223737154[2] = 0;
   out_2177740286223737154[3] = 1;
   out_2177740286223737154[4] = 0;
   out_2177740286223737154[5] = 0;
   out_2177740286223737154[6] = 0;
   out_2177740286223737154[7] = 0;
   out_2177740286223737154[8] = 0;
   out_2177740286223737154[9] = 0;
   out_2177740286223737154[10] = 0;
   out_2177740286223737154[11] = 0;
   out_2177740286223737154[12] = 0;
   out_2177740286223737154[13] = 0;
   out_2177740286223737154[14] = 0;
   out_2177740286223737154[15] = 0;
   out_2177740286223737154[16] = 0;
   out_2177740286223737154[17] = 0;
   out_2177740286223737154[18] = 0;
   out_2177740286223737154[19] = 0;
   out_2177740286223737154[20] = 0;
   out_2177740286223737154[21] = 0;
   out_2177740286223737154[22] = 1;
   out_2177740286223737154[23] = 0;
   out_2177740286223737154[24] = 0;
   out_2177740286223737154[25] = 0;
   out_2177740286223737154[26] = 0;
   out_2177740286223737154[27] = 0;
   out_2177740286223737154[28] = 0;
   out_2177740286223737154[29] = 0;
   out_2177740286223737154[30] = 0;
   out_2177740286223737154[31] = 0;
   out_2177740286223737154[32] = 0;
   out_2177740286223737154[33] = 0;
   out_2177740286223737154[34] = 0;
   out_2177740286223737154[35] = 0;
   out_2177740286223737154[36] = 0;
   out_2177740286223737154[37] = 0;
   out_2177740286223737154[38] = 0;
   out_2177740286223737154[39] = 0;
   out_2177740286223737154[40] = 0;
   out_2177740286223737154[41] = 1;
   out_2177740286223737154[42] = 0;
   out_2177740286223737154[43] = 0;
   out_2177740286223737154[44] = 0;
   out_2177740286223737154[45] = 0;
   out_2177740286223737154[46] = 0;
   out_2177740286223737154[47] = 0;
   out_2177740286223737154[48] = 0;
   out_2177740286223737154[49] = 0;
   out_2177740286223737154[50] = 0;
   out_2177740286223737154[51] = 0;
   out_2177740286223737154[52] = 0;
   out_2177740286223737154[53] = 0;
}
void h_14(double *state, double *unused, double *out_8645319870236688936) {
   out_8645319870236688936[0] = state[6];
   out_8645319870236688936[1] = state[7];
   out_8645319870236688936[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5575584146873741237) {
   out_5575584146873741237[0] = 0;
   out_5575584146873741237[1] = 0;
   out_5575584146873741237[2] = 0;
   out_5575584146873741237[3] = 0;
   out_5575584146873741237[4] = 0;
   out_5575584146873741237[5] = 0;
   out_5575584146873741237[6] = 1;
   out_5575584146873741237[7] = 0;
   out_5575584146873741237[8] = 0;
   out_5575584146873741237[9] = 0;
   out_5575584146873741237[10] = 0;
   out_5575584146873741237[11] = 0;
   out_5575584146873741237[12] = 0;
   out_5575584146873741237[13] = 0;
   out_5575584146873741237[14] = 0;
   out_5575584146873741237[15] = 0;
   out_5575584146873741237[16] = 0;
   out_5575584146873741237[17] = 0;
   out_5575584146873741237[18] = 0;
   out_5575584146873741237[19] = 0;
   out_5575584146873741237[20] = 0;
   out_5575584146873741237[21] = 0;
   out_5575584146873741237[22] = 0;
   out_5575584146873741237[23] = 0;
   out_5575584146873741237[24] = 0;
   out_5575584146873741237[25] = 1;
   out_5575584146873741237[26] = 0;
   out_5575584146873741237[27] = 0;
   out_5575584146873741237[28] = 0;
   out_5575584146873741237[29] = 0;
   out_5575584146873741237[30] = 0;
   out_5575584146873741237[31] = 0;
   out_5575584146873741237[32] = 0;
   out_5575584146873741237[33] = 0;
   out_5575584146873741237[34] = 0;
   out_5575584146873741237[35] = 0;
   out_5575584146873741237[36] = 0;
   out_5575584146873741237[37] = 0;
   out_5575584146873741237[38] = 0;
   out_5575584146873741237[39] = 0;
   out_5575584146873741237[40] = 0;
   out_5575584146873741237[41] = 0;
   out_5575584146873741237[42] = 0;
   out_5575584146873741237[43] = 0;
   out_5575584146873741237[44] = 1;
   out_5575584146873741237[45] = 0;
   out_5575584146873741237[46] = 0;
   out_5575584146873741237[47] = 0;
   out_5575584146873741237[48] = 0;
   out_5575584146873741237[49] = 0;
   out_5575584146873741237[50] = 0;
   out_5575584146873741237[51] = 0;
   out_5575584146873741237[52] = 0;
   out_5575584146873741237[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_2073371626948957855) {
  err_fun(nom_x, delta_x, out_2073371626948957855);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3644757065270032966) {
  inv_err_fun(nom_x, true_x, out_3644757065270032966);
}
void pose_H_mod_fun(double *state, double *out_7460425097286215429) {
  H_mod_fun(state, out_7460425097286215429);
}
void pose_f_fun(double *state, double dt, double *out_1134252718308190404) {
  f_fun(state,  dt, out_1134252718308190404);
}
void pose_F_fun(double *state, double dt, double *out_5487297800660641302) {
  F_fun(state,  dt, out_5487297800660641302);
}
void pose_h_4(double *state, double *unused, double *out_3652257176192454498) {
  h_4(state, unused, out_3652257176192454498);
}
void pose_H_4(double *state, double *unused, double *out_8658372579169113533) {
  H_4(state, unused, out_8658372579169113533);
}
void pose_h_10(double *state, double *unused, double *out_2149174133964093768) {
  h_10(state, unused, out_2149174133964093768);
}
void pose_H_10(double *state, double *unused, double *out_13221547140545076) {
  H_10(state, unused, out_13221547140545076);
}
void pose_h_13(double *state, double *unused, double *out_1226801577664685732) {
  h_13(state, unused, out_1226801577664685732);
}
void pose_H_13(double *state, double *unused, double *out_2177740286223737154) {
  H_13(state, unused, out_2177740286223737154);
}
void pose_h_14(double *state, double *unused, double *out_8645319870236688936) {
  h_14(state, unused, out_8645319870236688936);
}
void pose_H_14(double *state, double *unused, double *out_5575584146873741237) {
  H_14(state, unused, out_5575584146873741237);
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
