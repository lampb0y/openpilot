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
void err_fun(double *nom_x, double *delta_x, double *out_996140235671866823) {
   out_996140235671866823[0] = delta_x[0] + nom_x[0];
   out_996140235671866823[1] = delta_x[1] + nom_x[1];
   out_996140235671866823[2] = delta_x[2] + nom_x[2];
   out_996140235671866823[3] = delta_x[3] + nom_x[3];
   out_996140235671866823[4] = delta_x[4] + nom_x[4];
   out_996140235671866823[5] = delta_x[5] + nom_x[5];
   out_996140235671866823[6] = delta_x[6] + nom_x[6];
   out_996140235671866823[7] = delta_x[7] + nom_x[7];
   out_996140235671866823[8] = delta_x[8] + nom_x[8];
   out_996140235671866823[9] = delta_x[9] + nom_x[9];
   out_996140235671866823[10] = delta_x[10] + nom_x[10];
   out_996140235671866823[11] = delta_x[11] + nom_x[11];
   out_996140235671866823[12] = delta_x[12] + nom_x[12];
   out_996140235671866823[13] = delta_x[13] + nom_x[13];
   out_996140235671866823[14] = delta_x[14] + nom_x[14];
   out_996140235671866823[15] = delta_x[15] + nom_x[15];
   out_996140235671866823[16] = delta_x[16] + nom_x[16];
   out_996140235671866823[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4903132291590892772) {
   out_4903132291590892772[0] = -nom_x[0] + true_x[0];
   out_4903132291590892772[1] = -nom_x[1] + true_x[1];
   out_4903132291590892772[2] = -nom_x[2] + true_x[2];
   out_4903132291590892772[3] = -nom_x[3] + true_x[3];
   out_4903132291590892772[4] = -nom_x[4] + true_x[4];
   out_4903132291590892772[5] = -nom_x[5] + true_x[5];
   out_4903132291590892772[6] = -nom_x[6] + true_x[6];
   out_4903132291590892772[7] = -nom_x[7] + true_x[7];
   out_4903132291590892772[8] = -nom_x[8] + true_x[8];
   out_4903132291590892772[9] = -nom_x[9] + true_x[9];
   out_4903132291590892772[10] = -nom_x[10] + true_x[10];
   out_4903132291590892772[11] = -nom_x[11] + true_x[11];
   out_4903132291590892772[12] = -nom_x[12] + true_x[12];
   out_4903132291590892772[13] = -nom_x[13] + true_x[13];
   out_4903132291590892772[14] = -nom_x[14] + true_x[14];
   out_4903132291590892772[15] = -nom_x[15] + true_x[15];
   out_4903132291590892772[16] = -nom_x[16] + true_x[16];
   out_4903132291590892772[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8525890027988711082) {
   out_8525890027988711082[0] = 1.0;
   out_8525890027988711082[1] = 0.0;
   out_8525890027988711082[2] = 0.0;
   out_8525890027988711082[3] = 0.0;
   out_8525890027988711082[4] = 0.0;
   out_8525890027988711082[5] = 0.0;
   out_8525890027988711082[6] = 0.0;
   out_8525890027988711082[7] = 0.0;
   out_8525890027988711082[8] = 0.0;
   out_8525890027988711082[9] = 0.0;
   out_8525890027988711082[10] = 0.0;
   out_8525890027988711082[11] = 0.0;
   out_8525890027988711082[12] = 0.0;
   out_8525890027988711082[13] = 0.0;
   out_8525890027988711082[14] = 0.0;
   out_8525890027988711082[15] = 0.0;
   out_8525890027988711082[16] = 0.0;
   out_8525890027988711082[17] = 0.0;
   out_8525890027988711082[18] = 0.0;
   out_8525890027988711082[19] = 1.0;
   out_8525890027988711082[20] = 0.0;
   out_8525890027988711082[21] = 0.0;
   out_8525890027988711082[22] = 0.0;
   out_8525890027988711082[23] = 0.0;
   out_8525890027988711082[24] = 0.0;
   out_8525890027988711082[25] = 0.0;
   out_8525890027988711082[26] = 0.0;
   out_8525890027988711082[27] = 0.0;
   out_8525890027988711082[28] = 0.0;
   out_8525890027988711082[29] = 0.0;
   out_8525890027988711082[30] = 0.0;
   out_8525890027988711082[31] = 0.0;
   out_8525890027988711082[32] = 0.0;
   out_8525890027988711082[33] = 0.0;
   out_8525890027988711082[34] = 0.0;
   out_8525890027988711082[35] = 0.0;
   out_8525890027988711082[36] = 0.0;
   out_8525890027988711082[37] = 0.0;
   out_8525890027988711082[38] = 1.0;
   out_8525890027988711082[39] = 0.0;
   out_8525890027988711082[40] = 0.0;
   out_8525890027988711082[41] = 0.0;
   out_8525890027988711082[42] = 0.0;
   out_8525890027988711082[43] = 0.0;
   out_8525890027988711082[44] = 0.0;
   out_8525890027988711082[45] = 0.0;
   out_8525890027988711082[46] = 0.0;
   out_8525890027988711082[47] = 0.0;
   out_8525890027988711082[48] = 0.0;
   out_8525890027988711082[49] = 0.0;
   out_8525890027988711082[50] = 0.0;
   out_8525890027988711082[51] = 0.0;
   out_8525890027988711082[52] = 0.0;
   out_8525890027988711082[53] = 0.0;
   out_8525890027988711082[54] = 0.0;
   out_8525890027988711082[55] = 0.0;
   out_8525890027988711082[56] = 0.0;
   out_8525890027988711082[57] = 1.0;
   out_8525890027988711082[58] = 0.0;
   out_8525890027988711082[59] = 0.0;
   out_8525890027988711082[60] = 0.0;
   out_8525890027988711082[61] = 0.0;
   out_8525890027988711082[62] = 0.0;
   out_8525890027988711082[63] = 0.0;
   out_8525890027988711082[64] = 0.0;
   out_8525890027988711082[65] = 0.0;
   out_8525890027988711082[66] = 0.0;
   out_8525890027988711082[67] = 0.0;
   out_8525890027988711082[68] = 0.0;
   out_8525890027988711082[69] = 0.0;
   out_8525890027988711082[70] = 0.0;
   out_8525890027988711082[71] = 0.0;
   out_8525890027988711082[72] = 0.0;
   out_8525890027988711082[73] = 0.0;
   out_8525890027988711082[74] = 0.0;
   out_8525890027988711082[75] = 0.0;
   out_8525890027988711082[76] = 1.0;
   out_8525890027988711082[77] = 0.0;
   out_8525890027988711082[78] = 0.0;
   out_8525890027988711082[79] = 0.0;
   out_8525890027988711082[80] = 0.0;
   out_8525890027988711082[81] = 0.0;
   out_8525890027988711082[82] = 0.0;
   out_8525890027988711082[83] = 0.0;
   out_8525890027988711082[84] = 0.0;
   out_8525890027988711082[85] = 0.0;
   out_8525890027988711082[86] = 0.0;
   out_8525890027988711082[87] = 0.0;
   out_8525890027988711082[88] = 0.0;
   out_8525890027988711082[89] = 0.0;
   out_8525890027988711082[90] = 0.0;
   out_8525890027988711082[91] = 0.0;
   out_8525890027988711082[92] = 0.0;
   out_8525890027988711082[93] = 0.0;
   out_8525890027988711082[94] = 0.0;
   out_8525890027988711082[95] = 1.0;
   out_8525890027988711082[96] = 0.0;
   out_8525890027988711082[97] = 0.0;
   out_8525890027988711082[98] = 0.0;
   out_8525890027988711082[99] = 0.0;
   out_8525890027988711082[100] = 0.0;
   out_8525890027988711082[101] = 0.0;
   out_8525890027988711082[102] = 0.0;
   out_8525890027988711082[103] = 0.0;
   out_8525890027988711082[104] = 0.0;
   out_8525890027988711082[105] = 0.0;
   out_8525890027988711082[106] = 0.0;
   out_8525890027988711082[107] = 0.0;
   out_8525890027988711082[108] = 0.0;
   out_8525890027988711082[109] = 0.0;
   out_8525890027988711082[110] = 0.0;
   out_8525890027988711082[111] = 0.0;
   out_8525890027988711082[112] = 0.0;
   out_8525890027988711082[113] = 0.0;
   out_8525890027988711082[114] = 1.0;
   out_8525890027988711082[115] = 0.0;
   out_8525890027988711082[116] = 0.0;
   out_8525890027988711082[117] = 0.0;
   out_8525890027988711082[118] = 0.0;
   out_8525890027988711082[119] = 0.0;
   out_8525890027988711082[120] = 0.0;
   out_8525890027988711082[121] = 0.0;
   out_8525890027988711082[122] = 0.0;
   out_8525890027988711082[123] = 0.0;
   out_8525890027988711082[124] = 0.0;
   out_8525890027988711082[125] = 0.0;
   out_8525890027988711082[126] = 0.0;
   out_8525890027988711082[127] = 0.0;
   out_8525890027988711082[128] = 0.0;
   out_8525890027988711082[129] = 0.0;
   out_8525890027988711082[130] = 0.0;
   out_8525890027988711082[131] = 0.0;
   out_8525890027988711082[132] = 0.0;
   out_8525890027988711082[133] = 1.0;
   out_8525890027988711082[134] = 0.0;
   out_8525890027988711082[135] = 0.0;
   out_8525890027988711082[136] = 0.0;
   out_8525890027988711082[137] = 0.0;
   out_8525890027988711082[138] = 0.0;
   out_8525890027988711082[139] = 0.0;
   out_8525890027988711082[140] = 0.0;
   out_8525890027988711082[141] = 0.0;
   out_8525890027988711082[142] = 0.0;
   out_8525890027988711082[143] = 0.0;
   out_8525890027988711082[144] = 0.0;
   out_8525890027988711082[145] = 0.0;
   out_8525890027988711082[146] = 0.0;
   out_8525890027988711082[147] = 0.0;
   out_8525890027988711082[148] = 0.0;
   out_8525890027988711082[149] = 0.0;
   out_8525890027988711082[150] = 0.0;
   out_8525890027988711082[151] = 0.0;
   out_8525890027988711082[152] = 1.0;
   out_8525890027988711082[153] = 0.0;
   out_8525890027988711082[154] = 0.0;
   out_8525890027988711082[155] = 0.0;
   out_8525890027988711082[156] = 0.0;
   out_8525890027988711082[157] = 0.0;
   out_8525890027988711082[158] = 0.0;
   out_8525890027988711082[159] = 0.0;
   out_8525890027988711082[160] = 0.0;
   out_8525890027988711082[161] = 0.0;
   out_8525890027988711082[162] = 0.0;
   out_8525890027988711082[163] = 0.0;
   out_8525890027988711082[164] = 0.0;
   out_8525890027988711082[165] = 0.0;
   out_8525890027988711082[166] = 0.0;
   out_8525890027988711082[167] = 0.0;
   out_8525890027988711082[168] = 0.0;
   out_8525890027988711082[169] = 0.0;
   out_8525890027988711082[170] = 0.0;
   out_8525890027988711082[171] = 1.0;
   out_8525890027988711082[172] = 0.0;
   out_8525890027988711082[173] = 0.0;
   out_8525890027988711082[174] = 0.0;
   out_8525890027988711082[175] = 0.0;
   out_8525890027988711082[176] = 0.0;
   out_8525890027988711082[177] = 0.0;
   out_8525890027988711082[178] = 0.0;
   out_8525890027988711082[179] = 0.0;
   out_8525890027988711082[180] = 0.0;
   out_8525890027988711082[181] = 0.0;
   out_8525890027988711082[182] = 0.0;
   out_8525890027988711082[183] = 0.0;
   out_8525890027988711082[184] = 0.0;
   out_8525890027988711082[185] = 0.0;
   out_8525890027988711082[186] = 0.0;
   out_8525890027988711082[187] = 0.0;
   out_8525890027988711082[188] = 0.0;
   out_8525890027988711082[189] = 0.0;
   out_8525890027988711082[190] = 1.0;
   out_8525890027988711082[191] = 0.0;
   out_8525890027988711082[192] = 0.0;
   out_8525890027988711082[193] = 0.0;
   out_8525890027988711082[194] = 0.0;
   out_8525890027988711082[195] = 0.0;
   out_8525890027988711082[196] = 0.0;
   out_8525890027988711082[197] = 0.0;
   out_8525890027988711082[198] = 0.0;
   out_8525890027988711082[199] = 0.0;
   out_8525890027988711082[200] = 0.0;
   out_8525890027988711082[201] = 0.0;
   out_8525890027988711082[202] = 0.0;
   out_8525890027988711082[203] = 0.0;
   out_8525890027988711082[204] = 0.0;
   out_8525890027988711082[205] = 0.0;
   out_8525890027988711082[206] = 0.0;
   out_8525890027988711082[207] = 0.0;
   out_8525890027988711082[208] = 0.0;
   out_8525890027988711082[209] = 1.0;
   out_8525890027988711082[210] = 0.0;
   out_8525890027988711082[211] = 0.0;
   out_8525890027988711082[212] = 0.0;
   out_8525890027988711082[213] = 0.0;
   out_8525890027988711082[214] = 0.0;
   out_8525890027988711082[215] = 0.0;
   out_8525890027988711082[216] = 0.0;
   out_8525890027988711082[217] = 0.0;
   out_8525890027988711082[218] = 0.0;
   out_8525890027988711082[219] = 0.0;
   out_8525890027988711082[220] = 0.0;
   out_8525890027988711082[221] = 0.0;
   out_8525890027988711082[222] = 0.0;
   out_8525890027988711082[223] = 0.0;
   out_8525890027988711082[224] = 0.0;
   out_8525890027988711082[225] = 0.0;
   out_8525890027988711082[226] = 0.0;
   out_8525890027988711082[227] = 0.0;
   out_8525890027988711082[228] = 1.0;
   out_8525890027988711082[229] = 0.0;
   out_8525890027988711082[230] = 0.0;
   out_8525890027988711082[231] = 0.0;
   out_8525890027988711082[232] = 0.0;
   out_8525890027988711082[233] = 0.0;
   out_8525890027988711082[234] = 0.0;
   out_8525890027988711082[235] = 0.0;
   out_8525890027988711082[236] = 0.0;
   out_8525890027988711082[237] = 0.0;
   out_8525890027988711082[238] = 0.0;
   out_8525890027988711082[239] = 0.0;
   out_8525890027988711082[240] = 0.0;
   out_8525890027988711082[241] = 0.0;
   out_8525890027988711082[242] = 0.0;
   out_8525890027988711082[243] = 0.0;
   out_8525890027988711082[244] = 0.0;
   out_8525890027988711082[245] = 0.0;
   out_8525890027988711082[246] = 0.0;
   out_8525890027988711082[247] = 1.0;
   out_8525890027988711082[248] = 0.0;
   out_8525890027988711082[249] = 0.0;
   out_8525890027988711082[250] = 0.0;
   out_8525890027988711082[251] = 0.0;
   out_8525890027988711082[252] = 0.0;
   out_8525890027988711082[253] = 0.0;
   out_8525890027988711082[254] = 0.0;
   out_8525890027988711082[255] = 0.0;
   out_8525890027988711082[256] = 0.0;
   out_8525890027988711082[257] = 0.0;
   out_8525890027988711082[258] = 0.0;
   out_8525890027988711082[259] = 0.0;
   out_8525890027988711082[260] = 0.0;
   out_8525890027988711082[261] = 0.0;
   out_8525890027988711082[262] = 0.0;
   out_8525890027988711082[263] = 0.0;
   out_8525890027988711082[264] = 0.0;
   out_8525890027988711082[265] = 0.0;
   out_8525890027988711082[266] = 1.0;
   out_8525890027988711082[267] = 0.0;
   out_8525890027988711082[268] = 0.0;
   out_8525890027988711082[269] = 0.0;
   out_8525890027988711082[270] = 0.0;
   out_8525890027988711082[271] = 0.0;
   out_8525890027988711082[272] = 0.0;
   out_8525890027988711082[273] = 0.0;
   out_8525890027988711082[274] = 0.0;
   out_8525890027988711082[275] = 0.0;
   out_8525890027988711082[276] = 0.0;
   out_8525890027988711082[277] = 0.0;
   out_8525890027988711082[278] = 0.0;
   out_8525890027988711082[279] = 0.0;
   out_8525890027988711082[280] = 0.0;
   out_8525890027988711082[281] = 0.0;
   out_8525890027988711082[282] = 0.0;
   out_8525890027988711082[283] = 0.0;
   out_8525890027988711082[284] = 0.0;
   out_8525890027988711082[285] = 1.0;
   out_8525890027988711082[286] = 0.0;
   out_8525890027988711082[287] = 0.0;
   out_8525890027988711082[288] = 0.0;
   out_8525890027988711082[289] = 0.0;
   out_8525890027988711082[290] = 0.0;
   out_8525890027988711082[291] = 0.0;
   out_8525890027988711082[292] = 0.0;
   out_8525890027988711082[293] = 0.0;
   out_8525890027988711082[294] = 0.0;
   out_8525890027988711082[295] = 0.0;
   out_8525890027988711082[296] = 0.0;
   out_8525890027988711082[297] = 0.0;
   out_8525890027988711082[298] = 0.0;
   out_8525890027988711082[299] = 0.0;
   out_8525890027988711082[300] = 0.0;
   out_8525890027988711082[301] = 0.0;
   out_8525890027988711082[302] = 0.0;
   out_8525890027988711082[303] = 0.0;
   out_8525890027988711082[304] = 1.0;
   out_8525890027988711082[305] = 0.0;
   out_8525890027988711082[306] = 0.0;
   out_8525890027988711082[307] = 0.0;
   out_8525890027988711082[308] = 0.0;
   out_8525890027988711082[309] = 0.0;
   out_8525890027988711082[310] = 0.0;
   out_8525890027988711082[311] = 0.0;
   out_8525890027988711082[312] = 0.0;
   out_8525890027988711082[313] = 0.0;
   out_8525890027988711082[314] = 0.0;
   out_8525890027988711082[315] = 0.0;
   out_8525890027988711082[316] = 0.0;
   out_8525890027988711082[317] = 0.0;
   out_8525890027988711082[318] = 0.0;
   out_8525890027988711082[319] = 0.0;
   out_8525890027988711082[320] = 0.0;
   out_8525890027988711082[321] = 0.0;
   out_8525890027988711082[322] = 0.0;
   out_8525890027988711082[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4666706921186865905) {
   out_4666706921186865905[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4666706921186865905[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4666706921186865905[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4666706921186865905[3] = dt*state[12] + state[3];
   out_4666706921186865905[4] = dt*state[13] + state[4];
   out_4666706921186865905[5] = dt*state[14] + state[5];
   out_4666706921186865905[6] = state[6];
   out_4666706921186865905[7] = state[7];
   out_4666706921186865905[8] = state[8];
   out_4666706921186865905[9] = state[9];
   out_4666706921186865905[10] = state[10];
   out_4666706921186865905[11] = state[11];
   out_4666706921186865905[12] = state[12];
   out_4666706921186865905[13] = state[13];
   out_4666706921186865905[14] = state[14];
   out_4666706921186865905[15] = state[15];
   out_4666706921186865905[16] = state[16];
   out_4666706921186865905[17] = state[17];
}
void F_fun(double *state, double dt, double *out_253129372500992976) {
   out_253129372500992976[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_253129372500992976[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_253129372500992976[2] = 0;
   out_253129372500992976[3] = 0;
   out_253129372500992976[4] = 0;
   out_253129372500992976[5] = 0;
   out_253129372500992976[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_253129372500992976[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_253129372500992976[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_253129372500992976[9] = 0;
   out_253129372500992976[10] = 0;
   out_253129372500992976[11] = 0;
   out_253129372500992976[12] = 0;
   out_253129372500992976[13] = 0;
   out_253129372500992976[14] = 0;
   out_253129372500992976[15] = 0;
   out_253129372500992976[16] = 0;
   out_253129372500992976[17] = 0;
   out_253129372500992976[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_253129372500992976[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_253129372500992976[20] = 0;
   out_253129372500992976[21] = 0;
   out_253129372500992976[22] = 0;
   out_253129372500992976[23] = 0;
   out_253129372500992976[24] = 0;
   out_253129372500992976[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_253129372500992976[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_253129372500992976[27] = 0;
   out_253129372500992976[28] = 0;
   out_253129372500992976[29] = 0;
   out_253129372500992976[30] = 0;
   out_253129372500992976[31] = 0;
   out_253129372500992976[32] = 0;
   out_253129372500992976[33] = 0;
   out_253129372500992976[34] = 0;
   out_253129372500992976[35] = 0;
   out_253129372500992976[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_253129372500992976[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_253129372500992976[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_253129372500992976[39] = 0;
   out_253129372500992976[40] = 0;
   out_253129372500992976[41] = 0;
   out_253129372500992976[42] = 0;
   out_253129372500992976[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_253129372500992976[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_253129372500992976[45] = 0;
   out_253129372500992976[46] = 0;
   out_253129372500992976[47] = 0;
   out_253129372500992976[48] = 0;
   out_253129372500992976[49] = 0;
   out_253129372500992976[50] = 0;
   out_253129372500992976[51] = 0;
   out_253129372500992976[52] = 0;
   out_253129372500992976[53] = 0;
   out_253129372500992976[54] = 0;
   out_253129372500992976[55] = 0;
   out_253129372500992976[56] = 0;
   out_253129372500992976[57] = 1;
   out_253129372500992976[58] = 0;
   out_253129372500992976[59] = 0;
   out_253129372500992976[60] = 0;
   out_253129372500992976[61] = 0;
   out_253129372500992976[62] = 0;
   out_253129372500992976[63] = 0;
   out_253129372500992976[64] = 0;
   out_253129372500992976[65] = 0;
   out_253129372500992976[66] = dt;
   out_253129372500992976[67] = 0;
   out_253129372500992976[68] = 0;
   out_253129372500992976[69] = 0;
   out_253129372500992976[70] = 0;
   out_253129372500992976[71] = 0;
   out_253129372500992976[72] = 0;
   out_253129372500992976[73] = 0;
   out_253129372500992976[74] = 0;
   out_253129372500992976[75] = 0;
   out_253129372500992976[76] = 1;
   out_253129372500992976[77] = 0;
   out_253129372500992976[78] = 0;
   out_253129372500992976[79] = 0;
   out_253129372500992976[80] = 0;
   out_253129372500992976[81] = 0;
   out_253129372500992976[82] = 0;
   out_253129372500992976[83] = 0;
   out_253129372500992976[84] = 0;
   out_253129372500992976[85] = dt;
   out_253129372500992976[86] = 0;
   out_253129372500992976[87] = 0;
   out_253129372500992976[88] = 0;
   out_253129372500992976[89] = 0;
   out_253129372500992976[90] = 0;
   out_253129372500992976[91] = 0;
   out_253129372500992976[92] = 0;
   out_253129372500992976[93] = 0;
   out_253129372500992976[94] = 0;
   out_253129372500992976[95] = 1;
   out_253129372500992976[96] = 0;
   out_253129372500992976[97] = 0;
   out_253129372500992976[98] = 0;
   out_253129372500992976[99] = 0;
   out_253129372500992976[100] = 0;
   out_253129372500992976[101] = 0;
   out_253129372500992976[102] = 0;
   out_253129372500992976[103] = 0;
   out_253129372500992976[104] = dt;
   out_253129372500992976[105] = 0;
   out_253129372500992976[106] = 0;
   out_253129372500992976[107] = 0;
   out_253129372500992976[108] = 0;
   out_253129372500992976[109] = 0;
   out_253129372500992976[110] = 0;
   out_253129372500992976[111] = 0;
   out_253129372500992976[112] = 0;
   out_253129372500992976[113] = 0;
   out_253129372500992976[114] = 1;
   out_253129372500992976[115] = 0;
   out_253129372500992976[116] = 0;
   out_253129372500992976[117] = 0;
   out_253129372500992976[118] = 0;
   out_253129372500992976[119] = 0;
   out_253129372500992976[120] = 0;
   out_253129372500992976[121] = 0;
   out_253129372500992976[122] = 0;
   out_253129372500992976[123] = 0;
   out_253129372500992976[124] = 0;
   out_253129372500992976[125] = 0;
   out_253129372500992976[126] = 0;
   out_253129372500992976[127] = 0;
   out_253129372500992976[128] = 0;
   out_253129372500992976[129] = 0;
   out_253129372500992976[130] = 0;
   out_253129372500992976[131] = 0;
   out_253129372500992976[132] = 0;
   out_253129372500992976[133] = 1;
   out_253129372500992976[134] = 0;
   out_253129372500992976[135] = 0;
   out_253129372500992976[136] = 0;
   out_253129372500992976[137] = 0;
   out_253129372500992976[138] = 0;
   out_253129372500992976[139] = 0;
   out_253129372500992976[140] = 0;
   out_253129372500992976[141] = 0;
   out_253129372500992976[142] = 0;
   out_253129372500992976[143] = 0;
   out_253129372500992976[144] = 0;
   out_253129372500992976[145] = 0;
   out_253129372500992976[146] = 0;
   out_253129372500992976[147] = 0;
   out_253129372500992976[148] = 0;
   out_253129372500992976[149] = 0;
   out_253129372500992976[150] = 0;
   out_253129372500992976[151] = 0;
   out_253129372500992976[152] = 1;
   out_253129372500992976[153] = 0;
   out_253129372500992976[154] = 0;
   out_253129372500992976[155] = 0;
   out_253129372500992976[156] = 0;
   out_253129372500992976[157] = 0;
   out_253129372500992976[158] = 0;
   out_253129372500992976[159] = 0;
   out_253129372500992976[160] = 0;
   out_253129372500992976[161] = 0;
   out_253129372500992976[162] = 0;
   out_253129372500992976[163] = 0;
   out_253129372500992976[164] = 0;
   out_253129372500992976[165] = 0;
   out_253129372500992976[166] = 0;
   out_253129372500992976[167] = 0;
   out_253129372500992976[168] = 0;
   out_253129372500992976[169] = 0;
   out_253129372500992976[170] = 0;
   out_253129372500992976[171] = 1;
   out_253129372500992976[172] = 0;
   out_253129372500992976[173] = 0;
   out_253129372500992976[174] = 0;
   out_253129372500992976[175] = 0;
   out_253129372500992976[176] = 0;
   out_253129372500992976[177] = 0;
   out_253129372500992976[178] = 0;
   out_253129372500992976[179] = 0;
   out_253129372500992976[180] = 0;
   out_253129372500992976[181] = 0;
   out_253129372500992976[182] = 0;
   out_253129372500992976[183] = 0;
   out_253129372500992976[184] = 0;
   out_253129372500992976[185] = 0;
   out_253129372500992976[186] = 0;
   out_253129372500992976[187] = 0;
   out_253129372500992976[188] = 0;
   out_253129372500992976[189] = 0;
   out_253129372500992976[190] = 1;
   out_253129372500992976[191] = 0;
   out_253129372500992976[192] = 0;
   out_253129372500992976[193] = 0;
   out_253129372500992976[194] = 0;
   out_253129372500992976[195] = 0;
   out_253129372500992976[196] = 0;
   out_253129372500992976[197] = 0;
   out_253129372500992976[198] = 0;
   out_253129372500992976[199] = 0;
   out_253129372500992976[200] = 0;
   out_253129372500992976[201] = 0;
   out_253129372500992976[202] = 0;
   out_253129372500992976[203] = 0;
   out_253129372500992976[204] = 0;
   out_253129372500992976[205] = 0;
   out_253129372500992976[206] = 0;
   out_253129372500992976[207] = 0;
   out_253129372500992976[208] = 0;
   out_253129372500992976[209] = 1;
   out_253129372500992976[210] = 0;
   out_253129372500992976[211] = 0;
   out_253129372500992976[212] = 0;
   out_253129372500992976[213] = 0;
   out_253129372500992976[214] = 0;
   out_253129372500992976[215] = 0;
   out_253129372500992976[216] = 0;
   out_253129372500992976[217] = 0;
   out_253129372500992976[218] = 0;
   out_253129372500992976[219] = 0;
   out_253129372500992976[220] = 0;
   out_253129372500992976[221] = 0;
   out_253129372500992976[222] = 0;
   out_253129372500992976[223] = 0;
   out_253129372500992976[224] = 0;
   out_253129372500992976[225] = 0;
   out_253129372500992976[226] = 0;
   out_253129372500992976[227] = 0;
   out_253129372500992976[228] = 1;
   out_253129372500992976[229] = 0;
   out_253129372500992976[230] = 0;
   out_253129372500992976[231] = 0;
   out_253129372500992976[232] = 0;
   out_253129372500992976[233] = 0;
   out_253129372500992976[234] = 0;
   out_253129372500992976[235] = 0;
   out_253129372500992976[236] = 0;
   out_253129372500992976[237] = 0;
   out_253129372500992976[238] = 0;
   out_253129372500992976[239] = 0;
   out_253129372500992976[240] = 0;
   out_253129372500992976[241] = 0;
   out_253129372500992976[242] = 0;
   out_253129372500992976[243] = 0;
   out_253129372500992976[244] = 0;
   out_253129372500992976[245] = 0;
   out_253129372500992976[246] = 0;
   out_253129372500992976[247] = 1;
   out_253129372500992976[248] = 0;
   out_253129372500992976[249] = 0;
   out_253129372500992976[250] = 0;
   out_253129372500992976[251] = 0;
   out_253129372500992976[252] = 0;
   out_253129372500992976[253] = 0;
   out_253129372500992976[254] = 0;
   out_253129372500992976[255] = 0;
   out_253129372500992976[256] = 0;
   out_253129372500992976[257] = 0;
   out_253129372500992976[258] = 0;
   out_253129372500992976[259] = 0;
   out_253129372500992976[260] = 0;
   out_253129372500992976[261] = 0;
   out_253129372500992976[262] = 0;
   out_253129372500992976[263] = 0;
   out_253129372500992976[264] = 0;
   out_253129372500992976[265] = 0;
   out_253129372500992976[266] = 1;
   out_253129372500992976[267] = 0;
   out_253129372500992976[268] = 0;
   out_253129372500992976[269] = 0;
   out_253129372500992976[270] = 0;
   out_253129372500992976[271] = 0;
   out_253129372500992976[272] = 0;
   out_253129372500992976[273] = 0;
   out_253129372500992976[274] = 0;
   out_253129372500992976[275] = 0;
   out_253129372500992976[276] = 0;
   out_253129372500992976[277] = 0;
   out_253129372500992976[278] = 0;
   out_253129372500992976[279] = 0;
   out_253129372500992976[280] = 0;
   out_253129372500992976[281] = 0;
   out_253129372500992976[282] = 0;
   out_253129372500992976[283] = 0;
   out_253129372500992976[284] = 0;
   out_253129372500992976[285] = 1;
   out_253129372500992976[286] = 0;
   out_253129372500992976[287] = 0;
   out_253129372500992976[288] = 0;
   out_253129372500992976[289] = 0;
   out_253129372500992976[290] = 0;
   out_253129372500992976[291] = 0;
   out_253129372500992976[292] = 0;
   out_253129372500992976[293] = 0;
   out_253129372500992976[294] = 0;
   out_253129372500992976[295] = 0;
   out_253129372500992976[296] = 0;
   out_253129372500992976[297] = 0;
   out_253129372500992976[298] = 0;
   out_253129372500992976[299] = 0;
   out_253129372500992976[300] = 0;
   out_253129372500992976[301] = 0;
   out_253129372500992976[302] = 0;
   out_253129372500992976[303] = 0;
   out_253129372500992976[304] = 1;
   out_253129372500992976[305] = 0;
   out_253129372500992976[306] = 0;
   out_253129372500992976[307] = 0;
   out_253129372500992976[308] = 0;
   out_253129372500992976[309] = 0;
   out_253129372500992976[310] = 0;
   out_253129372500992976[311] = 0;
   out_253129372500992976[312] = 0;
   out_253129372500992976[313] = 0;
   out_253129372500992976[314] = 0;
   out_253129372500992976[315] = 0;
   out_253129372500992976[316] = 0;
   out_253129372500992976[317] = 0;
   out_253129372500992976[318] = 0;
   out_253129372500992976[319] = 0;
   out_253129372500992976[320] = 0;
   out_253129372500992976[321] = 0;
   out_253129372500992976[322] = 0;
   out_253129372500992976[323] = 1;
}
void h_4(double *state, double *unused, double *out_3753426107287910363) {
   out_3753426107287910363[0] = state[6] + state[9];
   out_3753426107287910363[1] = state[7] + state[10];
   out_3753426107287910363[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_6706191302082414221) {
   out_6706191302082414221[0] = 0;
   out_6706191302082414221[1] = 0;
   out_6706191302082414221[2] = 0;
   out_6706191302082414221[3] = 0;
   out_6706191302082414221[4] = 0;
   out_6706191302082414221[5] = 0;
   out_6706191302082414221[6] = 1;
   out_6706191302082414221[7] = 0;
   out_6706191302082414221[8] = 0;
   out_6706191302082414221[9] = 1;
   out_6706191302082414221[10] = 0;
   out_6706191302082414221[11] = 0;
   out_6706191302082414221[12] = 0;
   out_6706191302082414221[13] = 0;
   out_6706191302082414221[14] = 0;
   out_6706191302082414221[15] = 0;
   out_6706191302082414221[16] = 0;
   out_6706191302082414221[17] = 0;
   out_6706191302082414221[18] = 0;
   out_6706191302082414221[19] = 0;
   out_6706191302082414221[20] = 0;
   out_6706191302082414221[21] = 0;
   out_6706191302082414221[22] = 0;
   out_6706191302082414221[23] = 0;
   out_6706191302082414221[24] = 0;
   out_6706191302082414221[25] = 1;
   out_6706191302082414221[26] = 0;
   out_6706191302082414221[27] = 0;
   out_6706191302082414221[28] = 1;
   out_6706191302082414221[29] = 0;
   out_6706191302082414221[30] = 0;
   out_6706191302082414221[31] = 0;
   out_6706191302082414221[32] = 0;
   out_6706191302082414221[33] = 0;
   out_6706191302082414221[34] = 0;
   out_6706191302082414221[35] = 0;
   out_6706191302082414221[36] = 0;
   out_6706191302082414221[37] = 0;
   out_6706191302082414221[38] = 0;
   out_6706191302082414221[39] = 0;
   out_6706191302082414221[40] = 0;
   out_6706191302082414221[41] = 0;
   out_6706191302082414221[42] = 0;
   out_6706191302082414221[43] = 0;
   out_6706191302082414221[44] = 1;
   out_6706191302082414221[45] = 0;
   out_6706191302082414221[46] = 0;
   out_6706191302082414221[47] = 1;
   out_6706191302082414221[48] = 0;
   out_6706191302082414221[49] = 0;
   out_6706191302082414221[50] = 0;
   out_6706191302082414221[51] = 0;
   out_6706191302082414221[52] = 0;
   out_6706191302082414221[53] = 0;
}
void h_10(double *state, double *unused, double *out_891063394156909480) {
   out_891063394156909480[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_891063394156909480[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_891063394156909480[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_1961639265301712506) {
   out_1961639265301712506[0] = 0;
   out_1961639265301712506[1] = 9.8100000000000005*cos(state[1]);
   out_1961639265301712506[2] = 0;
   out_1961639265301712506[3] = 0;
   out_1961639265301712506[4] = -state[8];
   out_1961639265301712506[5] = state[7];
   out_1961639265301712506[6] = 0;
   out_1961639265301712506[7] = state[5];
   out_1961639265301712506[8] = -state[4];
   out_1961639265301712506[9] = 0;
   out_1961639265301712506[10] = 0;
   out_1961639265301712506[11] = 0;
   out_1961639265301712506[12] = 1;
   out_1961639265301712506[13] = 0;
   out_1961639265301712506[14] = 0;
   out_1961639265301712506[15] = 1;
   out_1961639265301712506[16] = 0;
   out_1961639265301712506[17] = 0;
   out_1961639265301712506[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_1961639265301712506[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_1961639265301712506[20] = 0;
   out_1961639265301712506[21] = state[8];
   out_1961639265301712506[22] = 0;
   out_1961639265301712506[23] = -state[6];
   out_1961639265301712506[24] = -state[5];
   out_1961639265301712506[25] = 0;
   out_1961639265301712506[26] = state[3];
   out_1961639265301712506[27] = 0;
   out_1961639265301712506[28] = 0;
   out_1961639265301712506[29] = 0;
   out_1961639265301712506[30] = 0;
   out_1961639265301712506[31] = 1;
   out_1961639265301712506[32] = 0;
   out_1961639265301712506[33] = 0;
   out_1961639265301712506[34] = 1;
   out_1961639265301712506[35] = 0;
   out_1961639265301712506[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_1961639265301712506[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_1961639265301712506[38] = 0;
   out_1961639265301712506[39] = -state[7];
   out_1961639265301712506[40] = state[6];
   out_1961639265301712506[41] = 0;
   out_1961639265301712506[42] = state[4];
   out_1961639265301712506[43] = -state[3];
   out_1961639265301712506[44] = 0;
   out_1961639265301712506[45] = 0;
   out_1961639265301712506[46] = 0;
   out_1961639265301712506[47] = 0;
   out_1961639265301712506[48] = 0;
   out_1961639265301712506[49] = 0;
   out_1961639265301712506[50] = 1;
   out_1961639265301712506[51] = 0;
   out_1961639265301712506[52] = 0;
   out_1961639265301712506[53] = 1;
}
void h_13(double *state, double *unused, double *out_736819841080804156) {
   out_736819841080804156[0] = state[3];
   out_736819841080804156[1] = state[4];
   out_736819841080804156[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8528278946294804594) {
   out_8528278946294804594[0] = 0;
   out_8528278946294804594[1] = 0;
   out_8528278946294804594[2] = 0;
   out_8528278946294804594[3] = 1;
   out_8528278946294804594[4] = 0;
   out_8528278946294804594[5] = 0;
   out_8528278946294804594[6] = 0;
   out_8528278946294804594[7] = 0;
   out_8528278946294804594[8] = 0;
   out_8528278946294804594[9] = 0;
   out_8528278946294804594[10] = 0;
   out_8528278946294804594[11] = 0;
   out_8528278946294804594[12] = 0;
   out_8528278946294804594[13] = 0;
   out_8528278946294804594[14] = 0;
   out_8528278946294804594[15] = 0;
   out_8528278946294804594[16] = 0;
   out_8528278946294804594[17] = 0;
   out_8528278946294804594[18] = 0;
   out_8528278946294804594[19] = 0;
   out_8528278946294804594[20] = 0;
   out_8528278946294804594[21] = 0;
   out_8528278946294804594[22] = 1;
   out_8528278946294804594[23] = 0;
   out_8528278946294804594[24] = 0;
   out_8528278946294804594[25] = 0;
   out_8528278946294804594[26] = 0;
   out_8528278946294804594[27] = 0;
   out_8528278946294804594[28] = 0;
   out_8528278946294804594[29] = 0;
   out_8528278946294804594[30] = 0;
   out_8528278946294804594[31] = 0;
   out_8528278946294804594[32] = 0;
   out_8528278946294804594[33] = 0;
   out_8528278946294804594[34] = 0;
   out_8528278946294804594[35] = 0;
   out_8528278946294804594[36] = 0;
   out_8528278946294804594[37] = 0;
   out_8528278946294804594[38] = 0;
   out_8528278946294804594[39] = 0;
   out_8528278946294804594[40] = 0;
   out_8528278946294804594[41] = 1;
   out_8528278946294804594[42] = 0;
   out_8528278946294804594[43] = 0;
   out_8528278946294804594[44] = 0;
   out_8528278946294804594[45] = 0;
   out_8528278946294804594[46] = 0;
   out_8528278946294804594[47] = 0;
   out_8528278946294804594[48] = 0;
   out_8528278946294804594[49] = 0;
   out_8528278946294804594[50] = 0;
   out_8528278946294804594[51] = 0;
   out_8528278946294804594[52] = 0;
   out_8528278946294804594[53] = 0;
}
void h_14(double *state, double *unused, double *out_6902843777528270382) {
   out_6902843777528270382[0] = state[6];
   out_6902843777528270382[1] = state[7];
   out_6902843777528270382[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7777311915287652866) {
   out_7777311915287652866[0] = 0;
   out_7777311915287652866[1] = 0;
   out_7777311915287652866[2] = 0;
   out_7777311915287652866[3] = 0;
   out_7777311915287652866[4] = 0;
   out_7777311915287652866[5] = 0;
   out_7777311915287652866[6] = 1;
   out_7777311915287652866[7] = 0;
   out_7777311915287652866[8] = 0;
   out_7777311915287652866[9] = 0;
   out_7777311915287652866[10] = 0;
   out_7777311915287652866[11] = 0;
   out_7777311915287652866[12] = 0;
   out_7777311915287652866[13] = 0;
   out_7777311915287652866[14] = 0;
   out_7777311915287652866[15] = 0;
   out_7777311915287652866[16] = 0;
   out_7777311915287652866[17] = 0;
   out_7777311915287652866[18] = 0;
   out_7777311915287652866[19] = 0;
   out_7777311915287652866[20] = 0;
   out_7777311915287652866[21] = 0;
   out_7777311915287652866[22] = 0;
   out_7777311915287652866[23] = 0;
   out_7777311915287652866[24] = 0;
   out_7777311915287652866[25] = 1;
   out_7777311915287652866[26] = 0;
   out_7777311915287652866[27] = 0;
   out_7777311915287652866[28] = 0;
   out_7777311915287652866[29] = 0;
   out_7777311915287652866[30] = 0;
   out_7777311915287652866[31] = 0;
   out_7777311915287652866[32] = 0;
   out_7777311915287652866[33] = 0;
   out_7777311915287652866[34] = 0;
   out_7777311915287652866[35] = 0;
   out_7777311915287652866[36] = 0;
   out_7777311915287652866[37] = 0;
   out_7777311915287652866[38] = 0;
   out_7777311915287652866[39] = 0;
   out_7777311915287652866[40] = 0;
   out_7777311915287652866[41] = 0;
   out_7777311915287652866[42] = 0;
   out_7777311915287652866[43] = 0;
   out_7777311915287652866[44] = 1;
   out_7777311915287652866[45] = 0;
   out_7777311915287652866[46] = 0;
   out_7777311915287652866[47] = 0;
   out_7777311915287652866[48] = 0;
   out_7777311915287652866[49] = 0;
   out_7777311915287652866[50] = 0;
   out_7777311915287652866[51] = 0;
   out_7777311915287652866[52] = 0;
   out_7777311915287652866[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_996140235671866823) {
  err_fun(nom_x, delta_x, out_996140235671866823);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4903132291590892772) {
  inv_err_fun(nom_x, true_x, out_4903132291590892772);
}
void pose_H_mod_fun(double *state, double *out_8525890027988711082) {
  H_mod_fun(state, out_8525890027988711082);
}
void pose_f_fun(double *state, double dt, double *out_4666706921186865905) {
  f_fun(state,  dt, out_4666706921186865905);
}
void pose_F_fun(double *state, double dt, double *out_253129372500992976) {
  F_fun(state,  dt, out_253129372500992976);
}
void pose_h_4(double *state, double *unused, double *out_3753426107287910363) {
  h_4(state, unused, out_3753426107287910363);
}
void pose_H_4(double *state, double *unused, double *out_6706191302082414221) {
  H_4(state, unused, out_6706191302082414221);
}
void pose_h_10(double *state, double *unused, double *out_891063394156909480) {
  h_10(state, unused, out_891063394156909480);
}
void pose_H_10(double *state, double *unused, double *out_1961639265301712506) {
  H_10(state, unused, out_1961639265301712506);
}
void pose_h_13(double *state, double *unused, double *out_736819841080804156) {
  h_13(state, unused, out_736819841080804156);
}
void pose_H_13(double *state, double *unused, double *out_8528278946294804594) {
  H_13(state, unused, out_8528278946294804594);
}
void pose_h_14(double *state, double *unused, double *out_6902843777528270382) {
  h_14(state, unused, out_6902843777528270382);
}
void pose_H_14(double *state, double *unused, double *out_7777311915287652866) {
  H_14(state, unused, out_7777311915287652866);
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
