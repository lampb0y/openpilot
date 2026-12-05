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
void err_fun(double *nom_x, double *delta_x, double *out_829330493104737677) {
   out_829330493104737677[0] = delta_x[0] + nom_x[0];
   out_829330493104737677[1] = delta_x[1] + nom_x[1];
   out_829330493104737677[2] = delta_x[2] + nom_x[2];
   out_829330493104737677[3] = delta_x[3] + nom_x[3];
   out_829330493104737677[4] = delta_x[4] + nom_x[4];
   out_829330493104737677[5] = delta_x[5] + nom_x[5];
   out_829330493104737677[6] = delta_x[6] + nom_x[6];
   out_829330493104737677[7] = delta_x[7] + nom_x[7];
   out_829330493104737677[8] = delta_x[8] + nom_x[8];
   out_829330493104737677[9] = delta_x[9] + nom_x[9];
   out_829330493104737677[10] = delta_x[10] + nom_x[10];
   out_829330493104737677[11] = delta_x[11] + nom_x[11];
   out_829330493104737677[12] = delta_x[12] + nom_x[12];
   out_829330493104737677[13] = delta_x[13] + nom_x[13];
   out_829330493104737677[14] = delta_x[14] + nom_x[14];
   out_829330493104737677[15] = delta_x[15] + nom_x[15];
   out_829330493104737677[16] = delta_x[16] + nom_x[16];
   out_829330493104737677[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3515609263712637858) {
   out_3515609263712637858[0] = -nom_x[0] + true_x[0];
   out_3515609263712637858[1] = -nom_x[1] + true_x[1];
   out_3515609263712637858[2] = -nom_x[2] + true_x[2];
   out_3515609263712637858[3] = -nom_x[3] + true_x[3];
   out_3515609263712637858[4] = -nom_x[4] + true_x[4];
   out_3515609263712637858[5] = -nom_x[5] + true_x[5];
   out_3515609263712637858[6] = -nom_x[6] + true_x[6];
   out_3515609263712637858[7] = -nom_x[7] + true_x[7];
   out_3515609263712637858[8] = -nom_x[8] + true_x[8];
   out_3515609263712637858[9] = -nom_x[9] + true_x[9];
   out_3515609263712637858[10] = -nom_x[10] + true_x[10];
   out_3515609263712637858[11] = -nom_x[11] + true_x[11];
   out_3515609263712637858[12] = -nom_x[12] + true_x[12];
   out_3515609263712637858[13] = -nom_x[13] + true_x[13];
   out_3515609263712637858[14] = -nom_x[14] + true_x[14];
   out_3515609263712637858[15] = -nom_x[15] + true_x[15];
   out_3515609263712637858[16] = -nom_x[16] + true_x[16];
   out_3515609263712637858[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5693198779580731615) {
   out_5693198779580731615[0] = 1.0;
   out_5693198779580731615[1] = 0.0;
   out_5693198779580731615[2] = 0.0;
   out_5693198779580731615[3] = 0.0;
   out_5693198779580731615[4] = 0.0;
   out_5693198779580731615[5] = 0.0;
   out_5693198779580731615[6] = 0.0;
   out_5693198779580731615[7] = 0.0;
   out_5693198779580731615[8] = 0.0;
   out_5693198779580731615[9] = 0.0;
   out_5693198779580731615[10] = 0.0;
   out_5693198779580731615[11] = 0.0;
   out_5693198779580731615[12] = 0.0;
   out_5693198779580731615[13] = 0.0;
   out_5693198779580731615[14] = 0.0;
   out_5693198779580731615[15] = 0.0;
   out_5693198779580731615[16] = 0.0;
   out_5693198779580731615[17] = 0.0;
   out_5693198779580731615[18] = 0.0;
   out_5693198779580731615[19] = 1.0;
   out_5693198779580731615[20] = 0.0;
   out_5693198779580731615[21] = 0.0;
   out_5693198779580731615[22] = 0.0;
   out_5693198779580731615[23] = 0.0;
   out_5693198779580731615[24] = 0.0;
   out_5693198779580731615[25] = 0.0;
   out_5693198779580731615[26] = 0.0;
   out_5693198779580731615[27] = 0.0;
   out_5693198779580731615[28] = 0.0;
   out_5693198779580731615[29] = 0.0;
   out_5693198779580731615[30] = 0.0;
   out_5693198779580731615[31] = 0.0;
   out_5693198779580731615[32] = 0.0;
   out_5693198779580731615[33] = 0.0;
   out_5693198779580731615[34] = 0.0;
   out_5693198779580731615[35] = 0.0;
   out_5693198779580731615[36] = 0.0;
   out_5693198779580731615[37] = 0.0;
   out_5693198779580731615[38] = 1.0;
   out_5693198779580731615[39] = 0.0;
   out_5693198779580731615[40] = 0.0;
   out_5693198779580731615[41] = 0.0;
   out_5693198779580731615[42] = 0.0;
   out_5693198779580731615[43] = 0.0;
   out_5693198779580731615[44] = 0.0;
   out_5693198779580731615[45] = 0.0;
   out_5693198779580731615[46] = 0.0;
   out_5693198779580731615[47] = 0.0;
   out_5693198779580731615[48] = 0.0;
   out_5693198779580731615[49] = 0.0;
   out_5693198779580731615[50] = 0.0;
   out_5693198779580731615[51] = 0.0;
   out_5693198779580731615[52] = 0.0;
   out_5693198779580731615[53] = 0.0;
   out_5693198779580731615[54] = 0.0;
   out_5693198779580731615[55] = 0.0;
   out_5693198779580731615[56] = 0.0;
   out_5693198779580731615[57] = 1.0;
   out_5693198779580731615[58] = 0.0;
   out_5693198779580731615[59] = 0.0;
   out_5693198779580731615[60] = 0.0;
   out_5693198779580731615[61] = 0.0;
   out_5693198779580731615[62] = 0.0;
   out_5693198779580731615[63] = 0.0;
   out_5693198779580731615[64] = 0.0;
   out_5693198779580731615[65] = 0.0;
   out_5693198779580731615[66] = 0.0;
   out_5693198779580731615[67] = 0.0;
   out_5693198779580731615[68] = 0.0;
   out_5693198779580731615[69] = 0.0;
   out_5693198779580731615[70] = 0.0;
   out_5693198779580731615[71] = 0.0;
   out_5693198779580731615[72] = 0.0;
   out_5693198779580731615[73] = 0.0;
   out_5693198779580731615[74] = 0.0;
   out_5693198779580731615[75] = 0.0;
   out_5693198779580731615[76] = 1.0;
   out_5693198779580731615[77] = 0.0;
   out_5693198779580731615[78] = 0.0;
   out_5693198779580731615[79] = 0.0;
   out_5693198779580731615[80] = 0.0;
   out_5693198779580731615[81] = 0.0;
   out_5693198779580731615[82] = 0.0;
   out_5693198779580731615[83] = 0.0;
   out_5693198779580731615[84] = 0.0;
   out_5693198779580731615[85] = 0.0;
   out_5693198779580731615[86] = 0.0;
   out_5693198779580731615[87] = 0.0;
   out_5693198779580731615[88] = 0.0;
   out_5693198779580731615[89] = 0.0;
   out_5693198779580731615[90] = 0.0;
   out_5693198779580731615[91] = 0.0;
   out_5693198779580731615[92] = 0.0;
   out_5693198779580731615[93] = 0.0;
   out_5693198779580731615[94] = 0.0;
   out_5693198779580731615[95] = 1.0;
   out_5693198779580731615[96] = 0.0;
   out_5693198779580731615[97] = 0.0;
   out_5693198779580731615[98] = 0.0;
   out_5693198779580731615[99] = 0.0;
   out_5693198779580731615[100] = 0.0;
   out_5693198779580731615[101] = 0.0;
   out_5693198779580731615[102] = 0.0;
   out_5693198779580731615[103] = 0.0;
   out_5693198779580731615[104] = 0.0;
   out_5693198779580731615[105] = 0.0;
   out_5693198779580731615[106] = 0.0;
   out_5693198779580731615[107] = 0.0;
   out_5693198779580731615[108] = 0.0;
   out_5693198779580731615[109] = 0.0;
   out_5693198779580731615[110] = 0.0;
   out_5693198779580731615[111] = 0.0;
   out_5693198779580731615[112] = 0.0;
   out_5693198779580731615[113] = 0.0;
   out_5693198779580731615[114] = 1.0;
   out_5693198779580731615[115] = 0.0;
   out_5693198779580731615[116] = 0.0;
   out_5693198779580731615[117] = 0.0;
   out_5693198779580731615[118] = 0.0;
   out_5693198779580731615[119] = 0.0;
   out_5693198779580731615[120] = 0.0;
   out_5693198779580731615[121] = 0.0;
   out_5693198779580731615[122] = 0.0;
   out_5693198779580731615[123] = 0.0;
   out_5693198779580731615[124] = 0.0;
   out_5693198779580731615[125] = 0.0;
   out_5693198779580731615[126] = 0.0;
   out_5693198779580731615[127] = 0.0;
   out_5693198779580731615[128] = 0.0;
   out_5693198779580731615[129] = 0.0;
   out_5693198779580731615[130] = 0.0;
   out_5693198779580731615[131] = 0.0;
   out_5693198779580731615[132] = 0.0;
   out_5693198779580731615[133] = 1.0;
   out_5693198779580731615[134] = 0.0;
   out_5693198779580731615[135] = 0.0;
   out_5693198779580731615[136] = 0.0;
   out_5693198779580731615[137] = 0.0;
   out_5693198779580731615[138] = 0.0;
   out_5693198779580731615[139] = 0.0;
   out_5693198779580731615[140] = 0.0;
   out_5693198779580731615[141] = 0.0;
   out_5693198779580731615[142] = 0.0;
   out_5693198779580731615[143] = 0.0;
   out_5693198779580731615[144] = 0.0;
   out_5693198779580731615[145] = 0.0;
   out_5693198779580731615[146] = 0.0;
   out_5693198779580731615[147] = 0.0;
   out_5693198779580731615[148] = 0.0;
   out_5693198779580731615[149] = 0.0;
   out_5693198779580731615[150] = 0.0;
   out_5693198779580731615[151] = 0.0;
   out_5693198779580731615[152] = 1.0;
   out_5693198779580731615[153] = 0.0;
   out_5693198779580731615[154] = 0.0;
   out_5693198779580731615[155] = 0.0;
   out_5693198779580731615[156] = 0.0;
   out_5693198779580731615[157] = 0.0;
   out_5693198779580731615[158] = 0.0;
   out_5693198779580731615[159] = 0.0;
   out_5693198779580731615[160] = 0.0;
   out_5693198779580731615[161] = 0.0;
   out_5693198779580731615[162] = 0.0;
   out_5693198779580731615[163] = 0.0;
   out_5693198779580731615[164] = 0.0;
   out_5693198779580731615[165] = 0.0;
   out_5693198779580731615[166] = 0.0;
   out_5693198779580731615[167] = 0.0;
   out_5693198779580731615[168] = 0.0;
   out_5693198779580731615[169] = 0.0;
   out_5693198779580731615[170] = 0.0;
   out_5693198779580731615[171] = 1.0;
   out_5693198779580731615[172] = 0.0;
   out_5693198779580731615[173] = 0.0;
   out_5693198779580731615[174] = 0.0;
   out_5693198779580731615[175] = 0.0;
   out_5693198779580731615[176] = 0.0;
   out_5693198779580731615[177] = 0.0;
   out_5693198779580731615[178] = 0.0;
   out_5693198779580731615[179] = 0.0;
   out_5693198779580731615[180] = 0.0;
   out_5693198779580731615[181] = 0.0;
   out_5693198779580731615[182] = 0.0;
   out_5693198779580731615[183] = 0.0;
   out_5693198779580731615[184] = 0.0;
   out_5693198779580731615[185] = 0.0;
   out_5693198779580731615[186] = 0.0;
   out_5693198779580731615[187] = 0.0;
   out_5693198779580731615[188] = 0.0;
   out_5693198779580731615[189] = 0.0;
   out_5693198779580731615[190] = 1.0;
   out_5693198779580731615[191] = 0.0;
   out_5693198779580731615[192] = 0.0;
   out_5693198779580731615[193] = 0.0;
   out_5693198779580731615[194] = 0.0;
   out_5693198779580731615[195] = 0.0;
   out_5693198779580731615[196] = 0.0;
   out_5693198779580731615[197] = 0.0;
   out_5693198779580731615[198] = 0.0;
   out_5693198779580731615[199] = 0.0;
   out_5693198779580731615[200] = 0.0;
   out_5693198779580731615[201] = 0.0;
   out_5693198779580731615[202] = 0.0;
   out_5693198779580731615[203] = 0.0;
   out_5693198779580731615[204] = 0.0;
   out_5693198779580731615[205] = 0.0;
   out_5693198779580731615[206] = 0.0;
   out_5693198779580731615[207] = 0.0;
   out_5693198779580731615[208] = 0.0;
   out_5693198779580731615[209] = 1.0;
   out_5693198779580731615[210] = 0.0;
   out_5693198779580731615[211] = 0.0;
   out_5693198779580731615[212] = 0.0;
   out_5693198779580731615[213] = 0.0;
   out_5693198779580731615[214] = 0.0;
   out_5693198779580731615[215] = 0.0;
   out_5693198779580731615[216] = 0.0;
   out_5693198779580731615[217] = 0.0;
   out_5693198779580731615[218] = 0.0;
   out_5693198779580731615[219] = 0.0;
   out_5693198779580731615[220] = 0.0;
   out_5693198779580731615[221] = 0.0;
   out_5693198779580731615[222] = 0.0;
   out_5693198779580731615[223] = 0.0;
   out_5693198779580731615[224] = 0.0;
   out_5693198779580731615[225] = 0.0;
   out_5693198779580731615[226] = 0.0;
   out_5693198779580731615[227] = 0.0;
   out_5693198779580731615[228] = 1.0;
   out_5693198779580731615[229] = 0.0;
   out_5693198779580731615[230] = 0.0;
   out_5693198779580731615[231] = 0.0;
   out_5693198779580731615[232] = 0.0;
   out_5693198779580731615[233] = 0.0;
   out_5693198779580731615[234] = 0.0;
   out_5693198779580731615[235] = 0.0;
   out_5693198779580731615[236] = 0.0;
   out_5693198779580731615[237] = 0.0;
   out_5693198779580731615[238] = 0.0;
   out_5693198779580731615[239] = 0.0;
   out_5693198779580731615[240] = 0.0;
   out_5693198779580731615[241] = 0.0;
   out_5693198779580731615[242] = 0.0;
   out_5693198779580731615[243] = 0.0;
   out_5693198779580731615[244] = 0.0;
   out_5693198779580731615[245] = 0.0;
   out_5693198779580731615[246] = 0.0;
   out_5693198779580731615[247] = 1.0;
   out_5693198779580731615[248] = 0.0;
   out_5693198779580731615[249] = 0.0;
   out_5693198779580731615[250] = 0.0;
   out_5693198779580731615[251] = 0.0;
   out_5693198779580731615[252] = 0.0;
   out_5693198779580731615[253] = 0.0;
   out_5693198779580731615[254] = 0.0;
   out_5693198779580731615[255] = 0.0;
   out_5693198779580731615[256] = 0.0;
   out_5693198779580731615[257] = 0.0;
   out_5693198779580731615[258] = 0.0;
   out_5693198779580731615[259] = 0.0;
   out_5693198779580731615[260] = 0.0;
   out_5693198779580731615[261] = 0.0;
   out_5693198779580731615[262] = 0.0;
   out_5693198779580731615[263] = 0.0;
   out_5693198779580731615[264] = 0.0;
   out_5693198779580731615[265] = 0.0;
   out_5693198779580731615[266] = 1.0;
   out_5693198779580731615[267] = 0.0;
   out_5693198779580731615[268] = 0.0;
   out_5693198779580731615[269] = 0.0;
   out_5693198779580731615[270] = 0.0;
   out_5693198779580731615[271] = 0.0;
   out_5693198779580731615[272] = 0.0;
   out_5693198779580731615[273] = 0.0;
   out_5693198779580731615[274] = 0.0;
   out_5693198779580731615[275] = 0.0;
   out_5693198779580731615[276] = 0.0;
   out_5693198779580731615[277] = 0.0;
   out_5693198779580731615[278] = 0.0;
   out_5693198779580731615[279] = 0.0;
   out_5693198779580731615[280] = 0.0;
   out_5693198779580731615[281] = 0.0;
   out_5693198779580731615[282] = 0.0;
   out_5693198779580731615[283] = 0.0;
   out_5693198779580731615[284] = 0.0;
   out_5693198779580731615[285] = 1.0;
   out_5693198779580731615[286] = 0.0;
   out_5693198779580731615[287] = 0.0;
   out_5693198779580731615[288] = 0.0;
   out_5693198779580731615[289] = 0.0;
   out_5693198779580731615[290] = 0.0;
   out_5693198779580731615[291] = 0.0;
   out_5693198779580731615[292] = 0.0;
   out_5693198779580731615[293] = 0.0;
   out_5693198779580731615[294] = 0.0;
   out_5693198779580731615[295] = 0.0;
   out_5693198779580731615[296] = 0.0;
   out_5693198779580731615[297] = 0.0;
   out_5693198779580731615[298] = 0.0;
   out_5693198779580731615[299] = 0.0;
   out_5693198779580731615[300] = 0.0;
   out_5693198779580731615[301] = 0.0;
   out_5693198779580731615[302] = 0.0;
   out_5693198779580731615[303] = 0.0;
   out_5693198779580731615[304] = 1.0;
   out_5693198779580731615[305] = 0.0;
   out_5693198779580731615[306] = 0.0;
   out_5693198779580731615[307] = 0.0;
   out_5693198779580731615[308] = 0.0;
   out_5693198779580731615[309] = 0.0;
   out_5693198779580731615[310] = 0.0;
   out_5693198779580731615[311] = 0.0;
   out_5693198779580731615[312] = 0.0;
   out_5693198779580731615[313] = 0.0;
   out_5693198779580731615[314] = 0.0;
   out_5693198779580731615[315] = 0.0;
   out_5693198779580731615[316] = 0.0;
   out_5693198779580731615[317] = 0.0;
   out_5693198779580731615[318] = 0.0;
   out_5693198779580731615[319] = 0.0;
   out_5693198779580731615[320] = 0.0;
   out_5693198779580731615[321] = 0.0;
   out_5693198779580731615[322] = 0.0;
   out_5693198779580731615[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8329909989266381778) {
   out_8329909989266381778[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8329909989266381778[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8329909989266381778[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8329909989266381778[3] = dt*state[12] + state[3];
   out_8329909989266381778[4] = dt*state[13] + state[4];
   out_8329909989266381778[5] = dt*state[14] + state[5];
   out_8329909989266381778[6] = state[6];
   out_8329909989266381778[7] = state[7];
   out_8329909989266381778[8] = state[8];
   out_8329909989266381778[9] = state[9];
   out_8329909989266381778[10] = state[10];
   out_8329909989266381778[11] = state[11];
   out_8329909989266381778[12] = state[12];
   out_8329909989266381778[13] = state[13];
   out_8329909989266381778[14] = state[14];
   out_8329909989266381778[15] = state[15];
   out_8329909989266381778[16] = state[16];
   out_8329909989266381778[17] = state[17];
}
void F_fun(double *state, double dt, double *out_320796890876582988) {
   out_320796890876582988[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_320796890876582988[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_320796890876582988[2] = 0;
   out_320796890876582988[3] = 0;
   out_320796890876582988[4] = 0;
   out_320796890876582988[5] = 0;
   out_320796890876582988[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_320796890876582988[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_320796890876582988[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_320796890876582988[9] = 0;
   out_320796890876582988[10] = 0;
   out_320796890876582988[11] = 0;
   out_320796890876582988[12] = 0;
   out_320796890876582988[13] = 0;
   out_320796890876582988[14] = 0;
   out_320796890876582988[15] = 0;
   out_320796890876582988[16] = 0;
   out_320796890876582988[17] = 0;
   out_320796890876582988[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_320796890876582988[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_320796890876582988[20] = 0;
   out_320796890876582988[21] = 0;
   out_320796890876582988[22] = 0;
   out_320796890876582988[23] = 0;
   out_320796890876582988[24] = 0;
   out_320796890876582988[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_320796890876582988[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_320796890876582988[27] = 0;
   out_320796890876582988[28] = 0;
   out_320796890876582988[29] = 0;
   out_320796890876582988[30] = 0;
   out_320796890876582988[31] = 0;
   out_320796890876582988[32] = 0;
   out_320796890876582988[33] = 0;
   out_320796890876582988[34] = 0;
   out_320796890876582988[35] = 0;
   out_320796890876582988[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_320796890876582988[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_320796890876582988[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_320796890876582988[39] = 0;
   out_320796890876582988[40] = 0;
   out_320796890876582988[41] = 0;
   out_320796890876582988[42] = 0;
   out_320796890876582988[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_320796890876582988[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_320796890876582988[45] = 0;
   out_320796890876582988[46] = 0;
   out_320796890876582988[47] = 0;
   out_320796890876582988[48] = 0;
   out_320796890876582988[49] = 0;
   out_320796890876582988[50] = 0;
   out_320796890876582988[51] = 0;
   out_320796890876582988[52] = 0;
   out_320796890876582988[53] = 0;
   out_320796890876582988[54] = 0;
   out_320796890876582988[55] = 0;
   out_320796890876582988[56] = 0;
   out_320796890876582988[57] = 1;
   out_320796890876582988[58] = 0;
   out_320796890876582988[59] = 0;
   out_320796890876582988[60] = 0;
   out_320796890876582988[61] = 0;
   out_320796890876582988[62] = 0;
   out_320796890876582988[63] = 0;
   out_320796890876582988[64] = 0;
   out_320796890876582988[65] = 0;
   out_320796890876582988[66] = dt;
   out_320796890876582988[67] = 0;
   out_320796890876582988[68] = 0;
   out_320796890876582988[69] = 0;
   out_320796890876582988[70] = 0;
   out_320796890876582988[71] = 0;
   out_320796890876582988[72] = 0;
   out_320796890876582988[73] = 0;
   out_320796890876582988[74] = 0;
   out_320796890876582988[75] = 0;
   out_320796890876582988[76] = 1;
   out_320796890876582988[77] = 0;
   out_320796890876582988[78] = 0;
   out_320796890876582988[79] = 0;
   out_320796890876582988[80] = 0;
   out_320796890876582988[81] = 0;
   out_320796890876582988[82] = 0;
   out_320796890876582988[83] = 0;
   out_320796890876582988[84] = 0;
   out_320796890876582988[85] = dt;
   out_320796890876582988[86] = 0;
   out_320796890876582988[87] = 0;
   out_320796890876582988[88] = 0;
   out_320796890876582988[89] = 0;
   out_320796890876582988[90] = 0;
   out_320796890876582988[91] = 0;
   out_320796890876582988[92] = 0;
   out_320796890876582988[93] = 0;
   out_320796890876582988[94] = 0;
   out_320796890876582988[95] = 1;
   out_320796890876582988[96] = 0;
   out_320796890876582988[97] = 0;
   out_320796890876582988[98] = 0;
   out_320796890876582988[99] = 0;
   out_320796890876582988[100] = 0;
   out_320796890876582988[101] = 0;
   out_320796890876582988[102] = 0;
   out_320796890876582988[103] = 0;
   out_320796890876582988[104] = dt;
   out_320796890876582988[105] = 0;
   out_320796890876582988[106] = 0;
   out_320796890876582988[107] = 0;
   out_320796890876582988[108] = 0;
   out_320796890876582988[109] = 0;
   out_320796890876582988[110] = 0;
   out_320796890876582988[111] = 0;
   out_320796890876582988[112] = 0;
   out_320796890876582988[113] = 0;
   out_320796890876582988[114] = 1;
   out_320796890876582988[115] = 0;
   out_320796890876582988[116] = 0;
   out_320796890876582988[117] = 0;
   out_320796890876582988[118] = 0;
   out_320796890876582988[119] = 0;
   out_320796890876582988[120] = 0;
   out_320796890876582988[121] = 0;
   out_320796890876582988[122] = 0;
   out_320796890876582988[123] = 0;
   out_320796890876582988[124] = 0;
   out_320796890876582988[125] = 0;
   out_320796890876582988[126] = 0;
   out_320796890876582988[127] = 0;
   out_320796890876582988[128] = 0;
   out_320796890876582988[129] = 0;
   out_320796890876582988[130] = 0;
   out_320796890876582988[131] = 0;
   out_320796890876582988[132] = 0;
   out_320796890876582988[133] = 1;
   out_320796890876582988[134] = 0;
   out_320796890876582988[135] = 0;
   out_320796890876582988[136] = 0;
   out_320796890876582988[137] = 0;
   out_320796890876582988[138] = 0;
   out_320796890876582988[139] = 0;
   out_320796890876582988[140] = 0;
   out_320796890876582988[141] = 0;
   out_320796890876582988[142] = 0;
   out_320796890876582988[143] = 0;
   out_320796890876582988[144] = 0;
   out_320796890876582988[145] = 0;
   out_320796890876582988[146] = 0;
   out_320796890876582988[147] = 0;
   out_320796890876582988[148] = 0;
   out_320796890876582988[149] = 0;
   out_320796890876582988[150] = 0;
   out_320796890876582988[151] = 0;
   out_320796890876582988[152] = 1;
   out_320796890876582988[153] = 0;
   out_320796890876582988[154] = 0;
   out_320796890876582988[155] = 0;
   out_320796890876582988[156] = 0;
   out_320796890876582988[157] = 0;
   out_320796890876582988[158] = 0;
   out_320796890876582988[159] = 0;
   out_320796890876582988[160] = 0;
   out_320796890876582988[161] = 0;
   out_320796890876582988[162] = 0;
   out_320796890876582988[163] = 0;
   out_320796890876582988[164] = 0;
   out_320796890876582988[165] = 0;
   out_320796890876582988[166] = 0;
   out_320796890876582988[167] = 0;
   out_320796890876582988[168] = 0;
   out_320796890876582988[169] = 0;
   out_320796890876582988[170] = 0;
   out_320796890876582988[171] = 1;
   out_320796890876582988[172] = 0;
   out_320796890876582988[173] = 0;
   out_320796890876582988[174] = 0;
   out_320796890876582988[175] = 0;
   out_320796890876582988[176] = 0;
   out_320796890876582988[177] = 0;
   out_320796890876582988[178] = 0;
   out_320796890876582988[179] = 0;
   out_320796890876582988[180] = 0;
   out_320796890876582988[181] = 0;
   out_320796890876582988[182] = 0;
   out_320796890876582988[183] = 0;
   out_320796890876582988[184] = 0;
   out_320796890876582988[185] = 0;
   out_320796890876582988[186] = 0;
   out_320796890876582988[187] = 0;
   out_320796890876582988[188] = 0;
   out_320796890876582988[189] = 0;
   out_320796890876582988[190] = 1;
   out_320796890876582988[191] = 0;
   out_320796890876582988[192] = 0;
   out_320796890876582988[193] = 0;
   out_320796890876582988[194] = 0;
   out_320796890876582988[195] = 0;
   out_320796890876582988[196] = 0;
   out_320796890876582988[197] = 0;
   out_320796890876582988[198] = 0;
   out_320796890876582988[199] = 0;
   out_320796890876582988[200] = 0;
   out_320796890876582988[201] = 0;
   out_320796890876582988[202] = 0;
   out_320796890876582988[203] = 0;
   out_320796890876582988[204] = 0;
   out_320796890876582988[205] = 0;
   out_320796890876582988[206] = 0;
   out_320796890876582988[207] = 0;
   out_320796890876582988[208] = 0;
   out_320796890876582988[209] = 1;
   out_320796890876582988[210] = 0;
   out_320796890876582988[211] = 0;
   out_320796890876582988[212] = 0;
   out_320796890876582988[213] = 0;
   out_320796890876582988[214] = 0;
   out_320796890876582988[215] = 0;
   out_320796890876582988[216] = 0;
   out_320796890876582988[217] = 0;
   out_320796890876582988[218] = 0;
   out_320796890876582988[219] = 0;
   out_320796890876582988[220] = 0;
   out_320796890876582988[221] = 0;
   out_320796890876582988[222] = 0;
   out_320796890876582988[223] = 0;
   out_320796890876582988[224] = 0;
   out_320796890876582988[225] = 0;
   out_320796890876582988[226] = 0;
   out_320796890876582988[227] = 0;
   out_320796890876582988[228] = 1;
   out_320796890876582988[229] = 0;
   out_320796890876582988[230] = 0;
   out_320796890876582988[231] = 0;
   out_320796890876582988[232] = 0;
   out_320796890876582988[233] = 0;
   out_320796890876582988[234] = 0;
   out_320796890876582988[235] = 0;
   out_320796890876582988[236] = 0;
   out_320796890876582988[237] = 0;
   out_320796890876582988[238] = 0;
   out_320796890876582988[239] = 0;
   out_320796890876582988[240] = 0;
   out_320796890876582988[241] = 0;
   out_320796890876582988[242] = 0;
   out_320796890876582988[243] = 0;
   out_320796890876582988[244] = 0;
   out_320796890876582988[245] = 0;
   out_320796890876582988[246] = 0;
   out_320796890876582988[247] = 1;
   out_320796890876582988[248] = 0;
   out_320796890876582988[249] = 0;
   out_320796890876582988[250] = 0;
   out_320796890876582988[251] = 0;
   out_320796890876582988[252] = 0;
   out_320796890876582988[253] = 0;
   out_320796890876582988[254] = 0;
   out_320796890876582988[255] = 0;
   out_320796890876582988[256] = 0;
   out_320796890876582988[257] = 0;
   out_320796890876582988[258] = 0;
   out_320796890876582988[259] = 0;
   out_320796890876582988[260] = 0;
   out_320796890876582988[261] = 0;
   out_320796890876582988[262] = 0;
   out_320796890876582988[263] = 0;
   out_320796890876582988[264] = 0;
   out_320796890876582988[265] = 0;
   out_320796890876582988[266] = 1;
   out_320796890876582988[267] = 0;
   out_320796890876582988[268] = 0;
   out_320796890876582988[269] = 0;
   out_320796890876582988[270] = 0;
   out_320796890876582988[271] = 0;
   out_320796890876582988[272] = 0;
   out_320796890876582988[273] = 0;
   out_320796890876582988[274] = 0;
   out_320796890876582988[275] = 0;
   out_320796890876582988[276] = 0;
   out_320796890876582988[277] = 0;
   out_320796890876582988[278] = 0;
   out_320796890876582988[279] = 0;
   out_320796890876582988[280] = 0;
   out_320796890876582988[281] = 0;
   out_320796890876582988[282] = 0;
   out_320796890876582988[283] = 0;
   out_320796890876582988[284] = 0;
   out_320796890876582988[285] = 1;
   out_320796890876582988[286] = 0;
   out_320796890876582988[287] = 0;
   out_320796890876582988[288] = 0;
   out_320796890876582988[289] = 0;
   out_320796890876582988[290] = 0;
   out_320796890876582988[291] = 0;
   out_320796890876582988[292] = 0;
   out_320796890876582988[293] = 0;
   out_320796890876582988[294] = 0;
   out_320796890876582988[295] = 0;
   out_320796890876582988[296] = 0;
   out_320796890876582988[297] = 0;
   out_320796890876582988[298] = 0;
   out_320796890876582988[299] = 0;
   out_320796890876582988[300] = 0;
   out_320796890876582988[301] = 0;
   out_320796890876582988[302] = 0;
   out_320796890876582988[303] = 0;
   out_320796890876582988[304] = 1;
   out_320796890876582988[305] = 0;
   out_320796890876582988[306] = 0;
   out_320796890876582988[307] = 0;
   out_320796890876582988[308] = 0;
   out_320796890876582988[309] = 0;
   out_320796890876582988[310] = 0;
   out_320796890876582988[311] = 0;
   out_320796890876582988[312] = 0;
   out_320796890876582988[313] = 0;
   out_320796890876582988[314] = 0;
   out_320796890876582988[315] = 0;
   out_320796890876582988[316] = 0;
   out_320796890876582988[317] = 0;
   out_320796890876582988[318] = 0;
   out_320796890876582988[319] = 0;
   out_320796890876582988[320] = 0;
   out_320796890876582988[321] = 0;
   out_320796890876582988[322] = 0;
   out_320796890876582988[323] = 1;
}
void h_4(double *state, double *unused, double *out_6851446354352656832) {
   out_6851446354352656832[0] = state[6] + state[9];
   out_6851446354352656832[1] = state[7] + state[10];
   out_6851446354352656832[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4495251297697833511) {
   out_4495251297697833511[0] = 0;
   out_4495251297697833511[1] = 0;
   out_4495251297697833511[2] = 0;
   out_4495251297697833511[3] = 0;
   out_4495251297697833511[4] = 0;
   out_4495251297697833511[5] = 0;
   out_4495251297697833511[6] = 1;
   out_4495251297697833511[7] = 0;
   out_4495251297697833511[8] = 0;
   out_4495251297697833511[9] = 1;
   out_4495251297697833511[10] = 0;
   out_4495251297697833511[11] = 0;
   out_4495251297697833511[12] = 0;
   out_4495251297697833511[13] = 0;
   out_4495251297697833511[14] = 0;
   out_4495251297697833511[15] = 0;
   out_4495251297697833511[16] = 0;
   out_4495251297697833511[17] = 0;
   out_4495251297697833511[18] = 0;
   out_4495251297697833511[19] = 0;
   out_4495251297697833511[20] = 0;
   out_4495251297697833511[21] = 0;
   out_4495251297697833511[22] = 0;
   out_4495251297697833511[23] = 0;
   out_4495251297697833511[24] = 0;
   out_4495251297697833511[25] = 1;
   out_4495251297697833511[26] = 0;
   out_4495251297697833511[27] = 0;
   out_4495251297697833511[28] = 1;
   out_4495251297697833511[29] = 0;
   out_4495251297697833511[30] = 0;
   out_4495251297697833511[31] = 0;
   out_4495251297697833511[32] = 0;
   out_4495251297697833511[33] = 0;
   out_4495251297697833511[34] = 0;
   out_4495251297697833511[35] = 0;
   out_4495251297697833511[36] = 0;
   out_4495251297697833511[37] = 0;
   out_4495251297697833511[38] = 0;
   out_4495251297697833511[39] = 0;
   out_4495251297697833511[40] = 0;
   out_4495251297697833511[41] = 0;
   out_4495251297697833511[42] = 0;
   out_4495251297697833511[43] = 0;
   out_4495251297697833511[44] = 1;
   out_4495251297697833511[45] = 0;
   out_4495251297697833511[46] = 0;
   out_4495251297697833511[47] = 1;
   out_4495251297697833511[48] = 0;
   out_4495251297697833511[49] = 0;
   out_4495251297697833511[50] = 0;
   out_4495251297697833511[51] = 0;
   out_4495251297697833511[52] = 0;
   out_4495251297697833511[53] = 0;
}
void h_10(double *state, double *unused, double *out_4358897524763112548) {
   out_4358897524763112548[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4358897524763112548[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4358897524763112548[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_7546957950708184944) {
   out_7546957950708184944[0] = 0;
   out_7546957950708184944[1] = 9.8100000000000005*cos(state[1]);
   out_7546957950708184944[2] = 0;
   out_7546957950708184944[3] = 0;
   out_7546957950708184944[4] = -state[8];
   out_7546957950708184944[5] = state[7];
   out_7546957950708184944[6] = 0;
   out_7546957950708184944[7] = state[5];
   out_7546957950708184944[8] = -state[4];
   out_7546957950708184944[9] = 0;
   out_7546957950708184944[10] = 0;
   out_7546957950708184944[11] = 0;
   out_7546957950708184944[12] = 1;
   out_7546957950708184944[13] = 0;
   out_7546957950708184944[14] = 0;
   out_7546957950708184944[15] = 1;
   out_7546957950708184944[16] = 0;
   out_7546957950708184944[17] = 0;
   out_7546957950708184944[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_7546957950708184944[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_7546957950708184944[20] = 0;
   out_7546957950708184944[21] = state[8];
   out_7546957950708184944[22] = 0;
   out_7546957950708184944[23] = -state[6];
   out_7546957950708184944[24] = -state[5];
   out_7546957950708184944[25] = 0;
   out_7546957950708184944[26] = state[3];
   out_7546957950708184944[27] = 0;
   out_7546957950708184944[28] = 0;
   out_7546957950708184944[29] = 0;
   out_7546957950708184944[30] = 0;
   out_7546957950708184944[31] = 1;
   out_7546957950708184944[32] = 0;
   out_7546957950708184944[33] = 0;
   out_7546957950708184944[34] = 1;
   out_7546957950708184944[35] = 0;
   out_7546957950708184944[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_7546957950708184944[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_7546957950708184944[38] = 0;
   out_7546957950708184944[39] = -state[7];
   out_7546957950708184944[40] = state[6];
   out_7546957950708184944[41] = 0;
   out_7546957950708184944[42] = state[4];
   out_7546957950708184944[43] = -state[3];
   out_7546957950708184944[44] = 0;
   out_7546957950708184944[45] = 0;
   out_7546957950708184944[46] = 0;
   out_7546957950708184944[47] = 0;
   out_7546957950708184944[48] = 0;
   out_7546957950708184944[49] = 0;
   out_7546957950708184944[50] = 1;
   out_7546957950708184944[51] = 0;
   out_7546957950708184944[52] = 0;
   out_7546957950708184944[53] = 1;
}
void h_13(double *state, double *unused, double *out_9136662130286837235) {
   out_9136662130286837235[0] = state[3];
   out_9136662130286837235[1] = state[4];
   out_9136662130286837235[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1282977472365500710) {
   out_1282977472365500710[0] = 0;
   out_1282977472365500710[1] = 0;
   out_1282977472365500710[2] = 0;
   out_1282977472365500710[3] = 1;
   out_1282977472365500710[4] = 0;
   out_1282977472365500710[5] = 0;
   out_1282977472365500710[6] = 0;
   out_1282977472365500710[7] = 0;
   out_1282977472365500710[8] = 0;
   out_1282977472365500710[9] = 0;
   out_1282977472365500710[10] = 0;
   out_1282977472365500710[11] = 0;
   out_1282977472365500710[12] = 0;
   out_1282977472365500710[13] = 0;
   out_1282977472365500710[14] = 0;
   out_1282977472365500710[15] = 0;
   out_1282977472365500710[16] = 0;
   out_1282977472365500710[17] = 0;
   out_1282977472365500710[18] = 0;
   out_1282977472365500710[19] = 0;
   out_1282977472365500710[20] = 0;
   out_1282977472365500710[21] = 0;
   out_1282977472365500710[22] = 1;
   out_1282977472365500710[23] = 0;
   out_1282977472365500710[24] = 0;
   out_1282977472365500710[25] = 0;
   out_1282977472365500710[26] = 0;
   out_1282977472365500710[27] = 0;
   out_1282977472365500710[28] = 0;
   out_1282977472365500710[29] = 0;
   out_1282977472365500710[30] = 0;
   out_1282977472365500710[31] = 0;
   out_1282977472365500710[32] = 0;
   out_1282977472365500710[33] = 0;
   out_1282977472365500710[34] = 0;
   out_1282977472365500710[35] = 0;
   out_1282977472365500710[36] = 0;
   out_1282977472365500710[37] = 0;
   out_1282977472365500710[38] = 0;
   out_1282977472365500710[39] = 0;
   out_1282977472365500710[40] = 0;
   out_1282977472365500710[41] = 1;
   out_1282977472365500710[42] = 0;
   out_1282977472365500710[43] = 0;
   out_1282977472365500710[44] = 0;
   out_1282977472365500710[45] = 0;
   out_1282977472365500710[46] = 0;
   out_1282977472365500710[47] = 0;
   out_1282977472365500710[48] = 0;
   out_1282977472365500710[49] = 0;
   out_1282977472365500710[50] = 0;
   out_1282977472365500710[51] = 0;
   out_1282977472365500710[52] = 0;
   out_1282977472365500710[53] = 0;
}
void h_14(double *state, double *unused, double *out_1703892510582778140) {
   out_1703892510582778140[0] = state[6];
   out_1703892510582778140[1] = state[7];
   out_1703892510582778140[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7578039729993205807) {
   out_7578039729993205807[0] = 0;
   out_7578039729993205807[1] = 0;
   out_7578039729993205807[2] = 0;
   out_7578039729993205807[3] = 0;
   out_7578039729993205807[4] = 0;
   out_7578039729993205807[5] = 0;
   out_7578039729993205807[6] = 1;
   out_7578039729993205807[7] = 0;
   out_7578039729993205807[8] = 0;
   out_7578039729993205807[9] = 0;
   out_7578039729993205807[10] = 0;
   out_7578039729993205807[11] = 0;
   out_7578039729993205807[12] = 0;
   out_7578039729993205807[13] = 0;
   out_7578039729993205807[14] = 0;
   out_7578039729993205807[15] = 0;
   out_7578039729993205807[16] = 0;
   out_7578039729993205807[17] = 0;
   out_7578039729993205807[18] = 0;
   out_7578039729993205807[19] = 0;
   out_7578039729993205807[20] = 0;
   out_7578039729993205807[21] = 0;
   out_7578039729993205807[22] = 0;
   out_7578039729993205807[23] = 0;
   out_7578039729993205807[24] = 0;
   out_7578039729993205807[25] = 1;
   out_7578039729993205807[26] = 0;
   out_7578039729993205807[27] = 0;
   out_7578039729993205807[28] = 0;
   out_7578039729993205807[29] = 0;
   out_7578039729993205807[30] = 0;
   out_7578039729993205807[31] = 0;
   out_7578039729993205807[32] = 0;
   out_7578039729993205807[33] = 0;
   out_7578039729993205807[34] = 0;
   out_7578039729993205807[35] = 0;
   out_7578039729993205807[36] = 0;
   out_7578039729993205807[37] = 0;
   out_7578039729993205807[38] = 0;
   out_7578039729993205807[39] = 0;
   out_7578039729993205807[40] = 0;
   out_7578039729993205807[41] = 0;
   out_7578039729993205807[42] = 0;
   out_7578039729993205807[43] = 0;
   out_7578039729993205807[44] = 1;
   out_7578039729993205807[45] = 0;
   out_7578039729993205807[46] = 0;
   out_7578039729993205807[47] = 0;
   out_7578039729993205807[48] = 0;
   out_7578039729993205807[49] = 0;
   out_7578039729993205807[50] = 0;
   out_7578039729993205807[51] = 0;
   out_7578039729993205807[52] = 0;
   out_7578039729993205807[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_829330493104737677) {
  err_fun(nom_x, delta_x, out_829330493104737677);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3515609263712637858) {
  inv_err_fun(nom_x, true_x, out_3515609263712637858);
}
void pose_H_mod_fun(double *state, double *out_5693198779580731615) {
  H_mod_fun(state, out_5693198779580731615);
}
void pose_f_fun(double *state, double dt, double *out_8329909989266381778) {
  f_fun(state,  dt, out_8329909989266381778);
}
void pose_F_fun(double *state, double dt, double *out_320796890876582988) {
  F_fun(state,  dt, out_320796890876582988);
}
void pose_h_4(double *state, double *unused, double *out_6851446354352656832) {
  h_4(state, unused, out_6851446354352656832);
}
void pose_H_4(double *state, double *unused, double *out_4495251297697833511) {
  H_4(state, unused, out_4495251297697833511);
}
void pose_h_10(double *state, double *unused, double *out_4358897524763112548) {
  h_10(state, unused, out_4358897524763112548);
}
void pose_H_10(double *state, double *unused, double *out_7546957950708184944) {
  H_10(state, unused, out_7546957950708184944);
}
void pose_h_13(double *state, double *unused, double *out_9136662130286837235) {
  h_13(state, unused, out_9136662130286837235);
}
void pose_H_13(double *state, double *unused, double *out_1282977472365500710) {
  H_13(state, unused, out_1282977472365500710);
}
void pose_h_14(double *state, double *unused, double *out_1703892510582778140) {
  h_14(state, unused, out_1703892510582778140);
}
void pose_H_14(double *state, double *unused, double *out_7578039729993205807) {
  H_14(state, unused, out_7578039729993205807);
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
