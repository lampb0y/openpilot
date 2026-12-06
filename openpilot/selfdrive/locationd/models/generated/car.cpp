#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_3187515749125291757) {
   out_3187515749125291757[0] = delta_x[0] + nom_x[0];
   out_3187515749125291757[1] = delta_x[1] + nom_x[1];
   out_3187515749125291757[2] = delta_x[2] + nom_x[2];
   out_3187515749125291757[3] = delta_x[3] + nom_x[3];
   out_3187515749125291757[4] = delta_x[4] + nom_x[4];
   out_3187515749125291757[5] = delta_x[5] + nom_x[5];
   out_3187515749125291757[6] = delta_x[6] + nom_x[6];
   out_3187515749125291757[7] = delta_x[7] + nom_x[7];
   out_3187515749125291757[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4068727972739159387) {
   out_4068727972739159387[0] = -nom_x[0] + true_x[0];
   out_4068727972739159387[1] = -nom_x[1] + true_x[1];
   out_4068727972739159387[2] = -nom_x[2] + true_x[2];
   out_4068727972739159387[3] = -nom_x[3] + true_x[3];
   out_4068727972739159387[4] = -nom_x[4] + true_x[4];
   out_4068727972739159387[5] = -nom_x[5] + true_x[5];
   out_4068727972739159387[6] = -nom_x[6] + true_x[6];
   out_4068727972739159387[7] = -nom_x[7] + true_x[7];
   out_4068727972739159387[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6918432334873070269) {
   out_6918432334873070269[0] = 1.0;
   out_6918432334873070269[1] = 0.0;
   out_6918432334873070269[2] = 0.0;
   out_6918432334873070269[3] = 0.0;
   out_6918432334873070269[4] = 0.0;
   out_6918432334873070269[5] = 0.0;
   out_6918432334873070269[6] = 0.0;
   out_6918432334873070269[7] = 0.0;
   out_6918432334873070269[8] = 0.0;
   out_6918432334873070269[9] = 0.0;
   out_6918432334873070269[10] = 1.0;
   out_6918432334873070269[11] = 0.0;
   out_6918432334873070269[12] = 0.0;
   out_6918432334873070269[13] = 0.0;
   out_6918432334873070269[14] = 0.0;
   out_6918432334873070269[15] = 0.0;
   out_6918432334873070269[16] = 0.0;
   out_6918432334873070269[17] = 0.0;
   out_6918432334873070269[18] = 0.0;
   out_6918432334873070269[19] = 0.0;
   out_6918432334873070269[20] = 1.0;
   out_6918432334873070269[21] = 0.0;
   out_6918432334873070269[22] = 0.0;
   out_6918432334873070269[23] = 0.0;
   out_6918432334873070269[24] = 0.0;
   out_6918432334873070269[25] = 0.0;
   out_6918432334873070269[26] = 0.0;
   out_6918432334873070269[27] = 0.0;
   out_6918432334873070269[28] = 0.0;
   out_6918432334873070269[29] = 0.0;
   out_6918432334873070269[30] = 1.0;
   out_6918432334873070269[31] = 0.0;
   out_6918432334873070269[32] = 0.0;
   out_6918432334873070269[33] = 0.0;
   out_6918432334873070269[34] = 0.0;
   out_6918432334873070269[35] = 0.0;
   out_6918432334873070269[36] = 0.0;
   out_6918432334873070269[37] = 0.0;
   out_6918432334873070269[38] = 0.0;
   out_6918432334873070269[39] = 0.0;
   out_6918432334873070269[40] = 1.0;
   out_6918432334873070269[41] = 0.0;
   out_6918432334873070269[42] = 0.0;
   out_6918432334873070269[43] = 0.0;
   out_6918432334873070269[44] = 0.0;
   out_6918432334873070269[45] = 0.0;
   out_6918432334873070269[46] = 0.0;
   out_6918432334873070269[47] = 0.0;
   out_6918432334873070269[48] = 0.0;
   out_6918432334873070269[49] = 0.0;
   out_6918432334873070269[50] = 1.0;
   out_6918432334873070269[51] = 0.0;
   out_6918432334873070269[52] = 0.0;
   out_6918432334873070269[53] = 0.0;
   out_6918432334873070269[54] = 0.0;
   out_6918432334873070269[55] = 0.0;
   out_6918432334873070269[56] = 0.0;
   out_6918432334873070269[57] = 0.0;
   out_6918432334873070269[58] = 0.0;
   out_6918432334873070269[59] = 0.0;
   out_6918432334873070269[60] = 1.0;
   out_6918432334873070269[61] = 0.0;
   out_6918432334873070269[62] = 0.0;
   out_6918432334873070269[63] = 0.0;
   out_6918432334873070269[64] = 0.0;
   out_6918432334873070269[65] = 0.0;
   out_6918432334873070269[66] = 0.0;
   out_6918432334873070269[67] = 0.0;
   out_6918432334873070269[68] = 0.0;
   out_6918432334873070269[69] = 0.0;
   out_6918432334873070269[70] = 1.0;
   out_6918432334873070269[71] = 0.0;
   out_6918432334873070269[72] = 0.0;
   out_6918432334873070269[73] = 0.0;
   out_6918432334873070269[74] = 0.0;
   out_6918432334873070269[75] = 0.0;
   out_6918432334873070269[76] = 0.0;
   out_6918432334873070269[77] = 0.0;
   out_6918432334873070269[78] = 0.0;
   out_6918432334873070269[79] = 0.0;
   out_6918432334873070269[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_7413438667391111577) {
   out_7413438667391111577[0] = state[0];
   out_7413438667391111577[1] = state[1];
   out_7413438667391111577[2] = state[2];
   out_7413438667391111577[3] = state[3];
   out_7413438667391111577[4] = state[4];
   out_7413438667391111577[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_7413438667391111577[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_7413438667391111577[7] = state[7];
   out_7413438667391111577[8] = state[8];
}
void F_fun(double *state, double dt, double *out_5070462021869345535) {
   out_5070462021869345535[0] = 1;
   out_5070462021869345535[1] = 0;
   out_5070462021869345535[2] = 0;
   out_5070462021869345535[3] = 0;
   out_5070462021869345535[4] = 0;
   out_5070462021869345535[5] = 0;
   out_5070462021869345535[6] = 0;
   out_5070462021869345535[7] = 0;
   out_5070462021869345535[8] = 0;
   out_5070462021869345535[9] = 0;
   out_5070462021869345535[10] = 1;
   out_5070462021869345535[11] = 0;
   out_5070462021869345535[12] = 0;
   out_5070462021869345535[13] = 0;
   out_5070462021869345535[14] = 0;
   out_5070462021869345535[15] = 0;
   out_5070462021869345535[16] = 0;
   out_5070462021869345535[17] = 0;
   out_5070462021869345535[18] = 0;
   out_5070462021869345535[19] = 0;
   out_5070462021869345535[20] = 1;
   out_5070462021869345535[21] = 0;
   out_5070462021869345535[22] = 0;
   out_5070462021869345535[23] = 0;
   out_5070462021869345535[24] = 0;
   out_5070462021869345535[25] = 0;
   out_5070462021869345535[26] = 0;
   out_5070462021869345535[27] = 0;
   out_5070462021869345535[28] = 0;
   out_5070462021869345535[29] = 0;
   out_5070462021869345535[30] = 1;
   out_5070462021869345535[31] = 0;
   out_5070462021869345535[32] = 0;
   out_5070462021869345535[33] = 0;
   out_5070462021869345535[34] = 0;
   out_5070462021869345535[35] = 0;
   out_5070462021869345535[36] = 0;
   out_5070462021869345535[37] = 0;
   out_5070462021869345535[38] = 0;
   out_5070462021869345535[39] = 0;
   out_5070462021869345535[40] = 1;
   out_5070462021869345535[41] = 0;
   out_5070462021869345535[42] = 0;
   out_5070462021869345535[43] = 0;
   out_5070462021869345535[44] = 0;
   out_5070462021869345535[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_5070462021869345535[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_5070462021869345535[47] = -dt*stiffness_front*state[0]/state[1];
   out_5070462021869345535[48] = -dt*stiffness_front*state[0]/state[1];
   out_5070462021869345535[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_5070462021869345535[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_5070462021869345535[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_5070462021869345535[52] = dt*stiffness_front*state[0]/state[1];
   out_5070462021869345535[53] = -9.8100000000000005*dt;
   out_5070462021869345535[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_5070462021869345535[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_5070462021869345535[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5070462021869345535[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5070462021869345535[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_5070462021869345535[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_5070462021869345535[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_5070462021869345535[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5070462021869345535[62] = 0;
   out_5070462021869345535[63] = 0;
   out_5070462021869345535[64] = 0;
   out_5070462021869345535[65] = 0;
   out_5070462021869345535[66] = 0;
   out_5070462021869345535[67] = 0;
   out_5070462021869345535[68] = 0;
   out_5070462021869345535[69] = 0;
   out_5070462021869345535[70] = 1;
   out_5070462021869345535[71] = 0;
   out_5070462021869345535[72] = 0;
   out_5070462021869345535[73] = 0;
   out_5070462021869345535[74] = 0;
   out_5070462021869345535[75] = 0;
   out_5070462021869345535[76] = 0;
   out_5070462021869345535[77] = 0;
   out_5070462021869345535[78] = 0;
   out_5070462021869345535[79] = 0;
   out_5070462021869345535[80] = 1;
}
void h_25(double *state, double *unused, double *out_520836065587823427) {
   out_520836065587823427[0] = state[6];
}
void H_25(double *state, double *unused, double *out_421409374983040318) {
   out_421409374983040318[0] = 0;
   out_421409374983040318[1] = 0;
   out_421409374983040318[2] = 0;
   out_421409374983040318[3] = 0;
   out_421409374983040318[4] = 0;
   out_421409374983040318[5] = 0;
   out_421409374983040318[6] = 1;
   out_421409374983040318[7] = 0;
   out_421409374983040318[8] = 0;
}
void h_24(double *state, double *unused, double *out_624092191527133340) {
   out_624092191527133340[0] = state[4];
   out_624092191527133340[1] = state[5];
}
void H_24(double *state, double *unused, double *out_5694903657896052912) {
   out_5694903657896052912[0] = 0;
   out_5694903657896052912[1] = 0;
   out_5694903657896052912[2] = 0;
   out_5694903657896052912[3] = 0;
   out_5694903657896052912[4] = 1;
   out_5694903657896052912[5] = 0;
   out_5694903657896052912[6] = 0;
   out_5694903657896052912[7] = 0;
   out_5694903657896052912[8] = 0;
   out_5694903657896052912[9] = 0;
   out_5694903657896052912[10] = 0;
   out_5694903657896052912[11] = 0;
   out_5694903657896052912[12] = 0;
   out_5694903657896052912[13] = 0;
   out_5694903657896052912[14] = 1;
   out_5694903657896052912[15] = 0;
   out_5694903657896052912[16] = 0;
   out_5694903657896052912[17] = 0;
}
void h_30(double *state, double *unused, double *out_9017496746851563419) {
   out_9017496746851563419[0] = state[4];
}
void H_30(double *state, double *unused, double *out_4106286955144567880) {
   out_4106286955144567880[0] = 0;
   out_4106286955144567880[1] = 0;
   out_4106286955144567880[2] = 0;
   out_4106286955144567880[3] = 0;
   out_4106286955144567880[4] = 1;
   out_4106286955144567880[5] = 0;
   out_4106286955144567880[6] = 0;
   out_4106286955144567880[7] = 0;
   out_4106286955144567880[8] = 0;
}
void h_26(double *state, double *unused, double *out_8825931442181510680) {
   out_8825931442181510680[0] = state[7];
}
void H_26(double *state, double *unused, double *out_3320093943891015906) {
   out_3320093943891015906[0] = 0;
   out_3320093943891015906[1] = 0;
   out_3320093943891015906[2] = 0;
   out_3320093943891015906[3] = 0;
   out_3320093943891015906[4] = 0;
   out_3320093943891015906[5] = 0;
   out_3320093943891015906[6] = 0;
   out_3320093943891015906[7] = 1;
   out_3320093943891015906[8] = 0;
}
void h_27(double *state, double *unused, double *out_3414405321577354220) {
   out_3414405321577354220[0] = state[3];
}
void H_27(double *state, double *unused, double *out_1882692883960624663) {
   out_1882692883960624663[0] = 0;
   out_1882692883960624663[1] = 0;
   out_1882692883960624663[2] = 0;
   out_1882692883960624663[3] = 1;
   out_1882692883960624663[4] = 0;
   out_1882692883960624663[5] = 0;
   out_1882692883960624663[6] = 0;
   out_1882692883960624663[7] = 0;
   out_1882692883960624663[8] = 0;
}
void h_29(double *state, double *unused, double *out_4015823479190717774) {
   out_4015823479190717774[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3596055610830175696) {
   out_3596055610830175696[0] = 0;
   out_3596055610830175696[1] = 1;
   out_3596055610830175696[2] = 0;
   out_3596055610830175696[3] = 0;
   out_3596055610830175696[4] = 0;
   out_3596055610830175696[5] = 0;
   out_3596055610830175696[6] = 0;
   out_3596055610830175696[7] = 0;
   out_3596055610830175696[8] = 0;
}
void h_28(double *state, double *unused, double *out_4501131969933818547) {
   out_4501131969933818547[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8678454627899706270) {
   out_8678454627899706270[0] = 1;
   out_8678454627899706270[1] = 0;
   out_8678454627899706270[2] = 0;
   out_8678454627899706270[3] = 0;
   out_8678454627899706270[4] = 0;
   out_8678454627899706270[5] = 0;
   out_8678454627899706270[6] = 0;
   out_8678454627899706270[7] = 0;
   out_8678454627899706270[8] = 0;
}
void h_31(double *state, double *unused, double *out_796030127872329316) {
   out_796030127872329316[0] = state[8];
}
void H_31(double *state, double *unused, double *out_3946302046124367382) {
   out_3946302046124367382[0] = 0;
   out_3946302046124367382[1] = 0;
   out_3946302046124367382[2] = 0;
   out_3946302046124367382[3] = 0;
   out_3946302046124367382[4] = 0;
   out_3946302046124367382[5] = 0;
   out_3946302046124367382[6] = 0;
   out_3946302046124367382[7] = 0;
   out_3946302046124367382[8] = 1;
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

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_3187515749125291757) {
  err_fun(nom_x, delta_x, out_3187515749125291757);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4068727972739159387) {
  inv_err_fun(nom_x, true_x, out_4068727972739159387);
}
void car_H_mod_fun(double *state, double *out_6918432334873070269) {
  H_mod_fun(state, out_6918432334873070269);
}
void car_f_fun(double *state, double dt, double *out_7413438667391111577) {
  f_fun(state,  dt, out_7413438667391111577);
}
void car_F_fun(double *state, double dt, double *out_5070462021869345535) {
  F_fun(state,  dt, out_5070462021869345535);
}
void car_h_25(double *state, double *unused, double *out_520836065587823427) {
  h_25(state, unused, out_520836065587823427);
}
void car_H_25(double *state, double *unused, double *out_421409374983040318) {
  H_25(state, unused, out_421409374983040318);
}
void car_h_24(double *state, double *unused, double *out_624092191527133340) {
  h_24(state, unused, out_624092191527133340);
}
void car_H_24(double *state, double *unused, double *out_5694903657896052912) {
  H_24(state, unused, out_5694903657896052912);
}
void car_h_30(double *state, double *unused, double *out_9017496746851563419) {
  h_30(state, unused, out_9017496746851563419);
}
void car_H_30(double *state, double *unused, double *out_4106286955144567880) {
  H_30(state, unused, out_4106286955144567880);
}
void car_h_26(double *state, double *unused, double *out_8825931442181510680) {
  h_26(state, unused, out_8825931442181510680);
}
void car_H_26(double *state, double *unused, double *out_3320093943891015906) {
  H_26(state, unused, out_3320093943891015906);
}
void car_h_27(double *state, double *unused, double *out_3414405321577354220) {
  h_27(state, unused, out_3414405321577354220);
}
void car_H_27(double *state, double *unused, double *out_1882692883960624663) {
  H_27(state, unused, out_1882692883960624663);
}
void car_h_29(double *state, double *unused, double *out_4015823479190717774) {
  h_29(state, unused, out_4015823479190717774);
}
void car_H_29(double *state, double *unused, double *out_3596055610830175696) {
  H_29(state, unused, out_3596055610830175696);
}
void car_h_28(double *state, double *unused, double *out_4501131969933818547) {
  h_28(state, unused, out_4501131969933818547);
}
void car_H_28(double *state, double *unused, double *out_8678454627899706270) {
  H_28(state, unused, out_8678454627899706270);
}
void car_h_31(double *state, double *unused, double *out_796030127872329316) {
  h_31(state, unused, out_796030127872329316);
}
void car_H_31(double *state, double *unused, double *out_3946302046124367382) {
  H_31(state, unused, out_3946302046124367382);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
