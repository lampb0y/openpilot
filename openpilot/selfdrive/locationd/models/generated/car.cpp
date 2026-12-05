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
void err_fun(double *nom_x, double *delta_x, double *out_6616384868718642179) {
   out_6616384868718642179[0] = delta_x[0] + nom_x[0];
   out_6616384868718642179[1] = delta_x[1] + nom_x[1];
   out_6616384868718642179[2] = delta_x[2] + nom_x[2];
   out_6616384868718642179[3] = delta_x[3] + nom_x[3];
   out_6616384868718642179[4] = delta_x[4] + nom_x[4];
   out_6616384868718642179[5] = delta_x[5] + nom_x[5];
   out_6616384868718642179[6] = delta_x[6] + nom_x[6];
   out_6616384868718642179[7] = delta_x[7] + nom_x[7];
   out_6616384868718642179[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_377960679515583292) {
   out_377960679515583292[0] = -nom_x[0] + true_x[0];
   out_377960679515583292[1] = -nom_x[1] + true_x[1];
   out_377960679515583292[2] = -nom_x[2] + true_x[2];
   out_377960679515583292[3] = -nom_x[3] + true_x[3];
   out_377960679515583292[4] = -nom_x[4] + true_x[4];
   out_377960679515583292[5] = -nom_x[5] + true_x[5];
   out_377960679515583292[6] = -nom_x[6] + true_x[6];
   out_377960679515583292[7] = -nom_x[7] + true_x[7];
   out_377960679515583292[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_932430234778347305) {
   out_932430234778347305[0] = 1.0;
   out_932430234778347305[1] = 0.0;
   out_932430234778347305[2] = 0.0;
   out_932430234778347305[3] = 0.0;
   out_932430234778347305[4] = 0.0;
   out_932430234778347305[5] = 0.0;
   out_932430234778347305[6] = 0.0;
   out_932430234778347305[7] = 0.0;
   out_932430234778347305[8] = 0.0;
   out_932430234778347305[9] = 0.0;
   out_932430234778347305[10] = 1.0;
   out_932430234778347305[11] = 0.0;
   out_932430234778347305[12] = 0.0;
   out_932430234778347305[13] = 0.0;
   out_932430234778347305[14] = 0.0;
   out_932430234778347305[15] = 0.0;
   out_932430234778347305[16] = 0.0;
   out_932430234778347305[17] = 0.0;
   out_932430234778347305[18] = 0.0;
   out_932430234778347305[19] = 0.0;
   out_932430234778347305[20] = 1.0;
   out_932430234778347305[21] = 0.0;
   out_932430234778347305[22] = 0.0;
   out_932430234778347305[23] = 0.0;
   out_932430234778347305[24] = 0.0;
   out_932430234778347305[25] = 0.0;
   out_932430234778347305[26] = 0.0;
   out_932430234778347305[27] = 0.0;
   out_932430234778347305[28] = 0.0;
   out_932430234778347305[29] = 0.0;
   out_932430234778347305[30] = 1.0;
   out_932430234778347305[31] = 0.0;
   out_932430234778347305[32] = 0.0;
   out_932430234778347305[33] = 0.0;
   out_932430234778347305[34] = 0.0;
   out_932430234778347305[35] = 0.0;
   out_932430234778347305[36] = 0.0;
   out_932430234778347305[37] = 0.0;
   out_932430234778347305[38] = 0.0;
   out_932430234778347305[39] = 0.0;
   out_932430234778347305[40] = 1.0;
   out_932430234778347305[41] = 0.0;
   out_932430234778347305[42] = 0.0;
   out_932430234778347305[43] = 0.0;
   out_932430234778347305[44] = 0.0;
   out_932430234778347305[45] = 0.0;
   out_932430234778347305[46] = 0.0;
   out_932430234778347305[47] = 0.0;
   out_932430234778347305[48] = 0.0;
   out_932430234778347305[49] = 0.0;
   out_932430234778347305[50] = 1.0;
   out_932430234778347305[51] = 0.0;
   out_932430234778347305[52] = 0.0;
   out_932430234778347305[53] = 0.0;
   out_932430234778347305[54] = 0.0;
   out_932430234778347305[55] = 0.0;
   out_932430234778347305[56] = 0.0;
   out_932430234778347305[57] = 0.0;
   out_932430234778347305[58] = 0.0;
   out_932430234778347305[59] = 0.0;
   out_932430234778347305[60] = 1.0;
   out_932430234778347305[61] = 0.0;
   out_932430234778347305[62] = 0.0;
   out_932430234778347305[63] = 0.0;
   out_932430234778347305[64] = 0.0;
   out_932430234778347305[65] = 0.0;
   out_932430234778347305[66] = 0.0;
   out_932430234778347305[67] = 0.0;
   out_932430234778347305[68] = 0.0;
   out_932430234778347305[69] = 0.0;
   out_932430234778347305[70] = 1.0;
   out_932430234778347305[71] = 0.0;
   out_932430234778347305[72] = 0.0;
   out_932430234778347305[73] = 0.0;
   out_932430234778347305[74] = 0.0;
   out_932430234778347305[75] = 0.0;
   out_932430234778347305[76] = 0.0;
   out_932430234778347305[77] = 0.0;
   out_932430234778347305[78] = 0.0;
   out_932430234778347305[79] = 0.0;
   out_932430234778347305[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6232129533179808531) {
   out_6232129533179808531[0] = state[0];
   out_6232129533179808531[1] = state[1];
   out_6232129533179808531[2] = state[2];
   out_6232129533179808531[3] = state[3];
   out_6232129533179808531[4] = state[4];
   out_6232129533179808531[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6232129533179808531[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6232129533179808531[7] = state[7];
   out_6232129533179808531[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7681028633495804261) {
   out_7681028633495804261[0] = 1;
   out_7681028633495804261[1] = 0;
   out_7681028633495804261[2] = 0;
   out_7681028633495804261[3] = 0;
   out_7681028633495804261[4] = 0;
   out_7681028633495804261[5] = 0;
   out_7681028633495804261[6] = 0;
   out_7681028633495804261[7] = 0;
   out_7681028633495804261[8] = 0;
   out_7681028633495804261[9] = 0;
   out_7681028633495804261[10] = 1;
   out_7681028633495804261[11] = 0;
   out_7681028633495804261[12] = 0;
   out_7681028633495804261[13] = 0;
   out_7681028633495804261[14] = 0;
   out_7681028633495804261[15] = 0;
   out_7681028633495804261[16] = 0;
   out_7681028633495804261[17] = 0;
   out_7681028633495804261[18] = 0;
   out_7681028633495804261[19] = 0;
   out_7681028633495804261[20] = 1;
   out_7681028633495804261[21] = 0;
   out_7681028633495804261[22] = 0;
   out_7681028633495804261[23] = 0;
   out_7681028633495804261[24] = 0;
   out_7681028633495804261[25] = 0;
   out_7681028633495804261[26] = 0;
   out_7681028633495804261[27] = 0;
   out_7681028633495804261[28] = 0;
   out_7681028633495804261[29] = 0;
   out_7681028633495804261[30] = 1;
   out_7681028633495804261[31] = 0;
   out_7681028633495804261[32] = 0;
   out_7681028633495804261[33] = 0;
   out_7681028633495804261[34] = 0;
   out_7681028633495804261[35] = 0;
   out_7681028633495804261[36] = 0;
   out_7681028633495804261[37] = 0;
   out_7681028633495804261[38] = 0;
   out_7681028633495804261[39] = 0;
   out_7681028633495804261[40] = 1;
   out_7681028633495804261[41] = 0;
   out_7681028633495804261[42] = 0;
   out_7681028633495804261[43] = 0;
   out_7681028633495804261[44] = 0;
   out_7681028633495804261[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7681028633495804261[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7681028633495804261[47] = -dt*stiffness_front*state[0]/state[1];
   out_7681028633495804261[48] = -dt*stiffness_front*state[0]/state[1];
   out_7681028633495804261[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7681028633495804261[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7681028633495804261[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7681028633495804261[52] = dt*stiffness_front*state[0]/state[1];
   out_7681028633495804261[53] = -9.8100000000000005*dt;
   out_7681028633495804261[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7681028633495804261[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7681028633495804261[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7681028633495804261[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7681028633495804261[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7681028633495804261[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7681028633495804261[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7681028633495804261[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7681028633495804261[62] = 0;
   out_7681028633495804261[63] = 0;
   out_7681028633495804261[64] = 0;
   out_7681028633495804261[65] = 0;
   out_7681028633495804261[66] = 0;
   out_7681028633495804261[67] = 0;
   out_7681028633495804261[68] = 0;
   out_7681028633495804261[69] = 0;
   out_7681028633495804261[70] = 1;
   out_7681028633495804261[71] = 0;
   out_7681028633495804261[72] = 0;
   out_7681028633495804261[73] = 0;
   out_7681028633495804261[74] = 0;
   out_7681028633495804261[75] = 0;
   out_7681028633495804261[76] = 0;
   out_7681028633495804261[77] = 0;
   out_7681028633495804261[78] = 0;
   out_7681028633495804261[79] = 0;
   out_7681028633495804261[80] = 1;
}
void h_25(double *state, double *unused, double *out_5217156160477061310) {
   out_5217156160477061310[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7556939437450225938) {
   out_7556939437450225938[0] = 0;
   out_7556939437450225938[1] = 0;
   out_7556939437450225938[2] = 0;
   out_7556939437450225938[3] = 0;
   out_7556939437450225938[4] = 0;
   out_7556939437450225938[5] = 0;
   out_7556939437450225938[6] = 1;
   out_7556939437450225938[7] = 0;
   out_7556939437450225938[8] = 0;
}
void h_24(double *state, double *unused, double *out_2942611377129013137) {
   out_2942611377129013137[0] = state[4];
   out_2942611377129013137[1] = state[5];
}
void H_24(double *state, double *unused, double *out_9201988200390221487) {
   out_9201988200390221487[0] = 0;
   out_9201988200390221487[1] = 0;
   out_9201988200390221487[2] = 0;
   out_9201988200390221487[3] = 0;
   out_9201988200390221487[4] = 1;
   out_9201988200390221487[5] = 0;
   out_9201988200390221487[6] = 0;
   out_9201988200390221487[7] = 0;
   out_9201988200390221487[8] = 0;
   out_9201988200390221487[9] = 0;
   out_9201988200390221487[10] = 0;
   out_9201988200390221487[11] = 0;
   out_9201988200390221487[12] = 0;
   out_9201988200390221487[13] = 0;
   out_9201988200390221487[14] = 1;
   out_9201988200390221487[15] = 0;
   out_9201988200390221487[16] = 0;
   out_9201988200390221487[17] = 0;
}
void h_30(double *state, double *unused, double *out_5374342828828190455) {
   out_5374342828828190455[0] = state[4];
}
void H_30(double *state, double *unused, double *out_8371471677752077051) {
   out_8371471677752077051[0] = 0;
   out_8371471677752077051[1] = 0;
   out_8371471677752077051[2] = 0;
   out_8371471677752077051[3] = 0;
   out_8371471677752077051[4] = 1;
   out_8371471677752077051[5] = 0;
   out_8371471677752077051[6] = 0;
   out_8371471677752077051[7] = 0;
   out_8371471677752077051[8] = 0;
}
void h_26(double *state, double *unused, double *out_5977658713504667972) {
   out_5977658713504667972[0] = state[7];
}
void H_26(double *state, double *unused, double *out_3815436118576169714) {
   out_3815436118576169714[0] = 0;
   out_3815436118576169714[1] = 0;
   out_3815436118576169714[2] = 0;
   out_3815436118576169714[3] = 0;
   out_3815436118576169714[4] = 0;
   out_3815436118576169714[5] = 0;
   out_3815436118576169714[6] = 0;
   out_3815436118576169714[7] = 1;
   out_3815436118576169714[8] = 0;
}
void h_27(double *state, double *unused, double *out_4104401945770847649) {
   out_4104401945770847649[0] = state[3];
}
void H_27(double *state, double *unused, double *out_6147877606568133834) {
   out_6147877606568133834[0] = 0;
   out_6147877606568133834[1] = 0;
   out_6147877606568133834[2] = 0;
   out_6147877606568133834[3] = 1;
   out_6147877606568133834[4] = 0;
   out_6147877606568133834[5] = 0;
   out_6147877606568133834[6] = 0;
   out_6147877606568133834[7] = 0;
   out_6147877606568133834[8] = 0;
}
void h_29(double *state, double *unused, double *out_7754514201462408804) {
   out_7754514201462408804[0] = state[1];
}
void H_29(double *state, double *unused, double *out_7861240333437684867) {
   out_7861240333437684867[0] = 0;
   out_7861240333437684867[1] = 1;
   out_7861240333437684867[2] = 0;
   out_7861240333437684867[3] = 0;
   out_7861240333437684867[4] = 0;
   out_7861240333437684867[5] = 0;
   out_7861240333437684867[6] = 0;
   out_7861240333437684867[7] = 0;
   out_7861240333437684867[8] = 0;
}
void h_28(double *state, double *unused, double *out_2151422776188199605) {
   out_2151422776188199605[0] = state[0];
}
void H_28(double *state, double *unused, double *out_5503104723202336175) {
   out_5503104723202336175[0] = 1;
   out_5503104723202336175[1] = 0;
   out_5503104723202336175[2] = 0;
   out_5503104723202336175[3] = 0;
   out_5503104723202336175[4] = 0;
   out_5503104723202336175[5] = 0;
   out_5503104723202336175[6] = 0;
   out_5503104723202336175[7] = 0;
   out_5503104723202336175[8] = 0;
}
void h_31(double *state, double *unused, double *out_1553679065873289626) {
   out_1553679065873289626[0] = state[8];
}
void H_31(double *state, double *unused, double *out_3189228016342818238) {
   out_3189228016342818238[0] = 0;
   out_3189228016342818238[1] = 0;
   out_3189228016342818238[2] = 0;
   out_3189228016342818238[3] = 0;
   out_3189228016342818238[4] = 0;
   out_3189228016342818238[5] = 0;
   out_3189228016342818238[6] = 0;
   out_3189228016342818238[7] = 0;
   out_3189228016342818238[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_6616384868718642179) {
  err_fun(nom_x, delta_x, out_6616384868718642179);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_377960679515583292) {
  inv_err_fun(nom_x, true_x, out_377960679515583292);
}
void car_H_mod_fun(double *state, double *out_932430234778347305) {
  H_mod_fun(state, out_932430234778347305);
}
void car_f_fun(double *state, double dt, double *out_6232129533179808531) {
  f_fun(state,  dt, out_6232129533179808531);
}
void car_F_fun(double *state, double dt, double *out_7681028633495804261) {
  F_fun(state,  dt, out_7681028633495804261);
}
void car_h_25(double *state, double *unused, double *out_5217156160477061310) {
  h_25(state, unused, out_5217156160477061310);
}
void car_H_25(double *state, double *unused, double *out_7556939437450225938) {
  H_25(state, unused, out_7556939437450225938);
}
void car_h_24(double *state, double *unused, double *out_2942611377129013137) {
  h_24(state, unused, out_2942611377129013137);
}
void car_H_24(double *state, double *unused, double *out_9201988200390221487) {
  H_24(state, unused, out_9201988200390221487);
}
void car_h_30(double *state, double *unused, double *out_5374342828828190455) {
  h_30(state, unused, out_5374342828828190455);
}
void car_H_30(double *state, double *unused, double *out_8371471677752077051) {
  H_30(state, unused, out_8371471677752077051);
}
void car_h_26(double *state, double *unused, double *out_5977658713504667972) {
  h_26(state, unused, out_5977658713504667972);
}
void car_H_26(double *state, double *unused, double *out_3815436118576169714) {
  H_26(state, unused, out_3815436118576169714);
}
void car_h_27(double *state, double *unused, double *out_4104401945770847649) {
  h_27(state, unused, out_4104401945770847649);
}
void car_H_27(double *state, double *unused, double *out_6147877606568133834) {
  H_27(state, unused, out_6147877606568133834);
}
void car_h_29(double *state, double *unused, double *out_7754514201462408804) {
  h_29(state, unused, out_7754514201462408804);
}
void car_H_29(double *state, double *unused, double *out_7861240333437684867) {
  H_29(state, unused, out_7861240333437684867);
}
void car_h_28(double *state, double *unused, double *out_2151422776188199605) {
  h_28(state, unused, out_2151422776188199605);
}
void car_H_28(double *state, double *unused, double *out_5503104723202336175) {
  H_28(state, unused, out_5503104723202336175);
}
void car_h_31(double *state, double *unused, double *out_1553679065873289626) {
  h_31(state, unused, out_1553679065873289626);
}
void car_H_31(double *state, double *unused, double *out_3189228016342818238) {
  H_31(state, unused, out_3189228016342818238);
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
