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
void err_fun(double *nom_x, double *delta_x, double *out_8748643186571750198) {
   out_8748643186571750198[0] = delta_x[0] + nom_x[0];
   out_8748643186571750198[1] = delta_x[1] + nom_x[1];
   out_8748643186571750198[2] = delta_x[2] + nom_x[2];
   out_8748643186571750198[3] = delta_x[3] + nom_x[3];
   out_8748643186571750198[4] = delta_x[4] + nom_x[4];
   out_8748643186571750198[5] = delta_x[5] + nom_x[5];
   out_8748643186571750198[6] = delta_x[6] + nom_x[6];
   out_8748643186571750198[7] = delta_x[7] + nom_x[7];
   out_8748643186571750198[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1399865705584789996) {
   out_1399865705584789996[0] = -nom_x[0] + true_x[0];
   out_1399865705584789996[1] = -nom_x[1] + true_x[1];
   out_1399865705584789996[2] = -nom_x[2] + true_x[2];
   out_1399865705584789996[3] = -nom_x[3] + true_x[3];
   out_1399865705584789996[4] = -nom_x[4] + true_x[4];
   out_1399865705584789996[5] = -nom_x[5] + true_x[5];
   out_1399865705584789996[6] = -nom_x[6] + true_x[6];
   out_1399865705584789996[7] = -nom_x[7] + true_x[7];
   out_1399865705584789996[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7798893401188552426) {
   out_7798893401188552426[0] = 1.0;
   out_7798893401188552426[1] = 0.0;
   out_7798893401188552426[2] = 0.0;
   out_7798893401188552426[3] = 0.0;
   out_7798893401188552426[4] = 0.0;
   out_7798893401188552426[5] = 0.0;
   out_7798893401188552426[6] = 0.0;
   out_7798893401188552426[7] = 0.0;
   out_7798893401188552426[8] = 0.0;
   out_7798893401188552426[9] = 0.0;
   out_7798893401188552426[10] = 1.0;
   out_7798893401188552426[11] = 0.0;
   out_7798893401188552426[12] = 0.0;
   out_7798893401188552426[13] = 0.0;
   out_7798893401188552426[14] = 0.0;
   out_7798893401188552426[15] = 0.0;
   out_7798893401188552426[16] = 0.0;
   out_7798893401188552426[17] = 0.0;
   out_7798893401188552426[18] = 0.0;
   out_7798893401188552426[19] = 0.0;
   out_7798893401188552426[20] = 1.0;
   out_7798893401188552426[21] = 0.0;
   out_7798893401188552426[22] = 0.0;
   out_7798893401188552426[23] = 0.0;
   out_7798893401188552426[24] = 0.0;
   out_7798893401188552426[25] = 0.0;
   out_7798893401188552426[26] = 0.0;
   out_7798893401188552426[27] = 0.0;
   out_7798893401188552426[28] = 0.0;
   out_7798893401188552426[29] = 0.0;
   out_7798893401188552426[30] = 1.0;
   out_7798893401188552426[31] = 0.0;
   out_7798893401188552426[32] = 0.0;
   out_7798893401188552426[33] = 0.0;
   out_7798893401188552426[34] = 0.0;
   out_7798893401188552426[35] = 0.0;
   out_7798893401188552426[36] = 0.0;
   out_7798893401188552426[37] = 0.0;
   out_7798893401188552426[38] = 0.0;
   out_7798893401188552426[39] = 0.0;
   out_7798893401188552426[40] = 1.0;
   out_7798893401188552426[41] = 0.0;
   out_7798893401188552426[42] = 0.0;
   out_7798893401188552426[43] = 0.0;
   out_7798893401188552426[44] = 0.0;
   out_7798893401188552426[45] = 0.0;
   out_7798893401188552426[46] = 0.0;
   out_7798893401188552426[47] = 0.0;
   out_7798893401188552426[48] = 0.0;
   out_7798893401188552426[49] = 0.0;
   out_7798893401188552426[50] = 1.0;
   out_7798893401188552426[51] = 0.0;
   out_7798893401188552426[52] = 0.0;
   out_7798893401188552426[53] = 0.0;
   out_7798893401188552426[54] = 0.0;
   out_7798893401188552426[55] = 0.0;
   out_7798893401188552426[56] = 0.0;
   out_7798893401188552426[57] = 0.0;
   out_7798893401188552426[58] = 0.0;
   out_7798893401188552426[59] = 0.0;
   out_7798893401188552426[60] = 1.0;
   out_7798893401188552426[61] = 0.0;
   out_7798893401188552426[62] = 0.0;
   out_7798893401188552426[63] = 0.0;
   out_7798893401188552426[64] = 0.0;
   out_7798893401188552426[65] = 0.0;
   out_7798893401188552426[66] = 0.0;
   out_7798893401188552426[67] = 0.0;
   out_7798893401188552426[68] = 0.0;
   out_7798893401188552426[69] = 0.0;
   out_7798893401188552426[70] = 1.0;
   out_7798893401188552426[71] = 0.0;
   out_7798893401188552426[72] = 0.0;
   out_7798893401188552426[73] = 0.0;
   out_7798893401188552426[74] = 0.0;
   out_7798893401188552426[75] = 0.0;
   out_7798893401188552426[76] = 0.0;
   out_7798893401188552426[77] = 0.0;
   out_7798893401188552426[78] = 0.0;
   out_7798893401188552426[79] = 0.0;
   out_7798893401188552426[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2172951797253582140) {
   out_2172951797253582140[0] = state[0];
   out_2172951797253582140[1] = state[1];
   out_2172951797253582140[2] = state[2];
   out_2172951797253582140[3] = state[3];
   out_2172951797253582140[4] = state[4];
   out_2172951797253582140[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_2172951797253582140[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2172951797253582140[7] = state[7];
   out_2172951797253582140[8] = state[8];
}
void F_fun(double *state, double dt, double *out_445762059128250025) {
   out_445762059128250025[0] = 1;
   out_445762059128250025[1] = 0;
   out_445762059128250025[2] = 0;
   out_445762059128250025[3] = 0;
   out_445762059128250025[4] = 0;
   out_445762059128250025[5] = 0;
   out_445762059128250025[6] = 0;
   out_445762059128250025[7] = 0;
   out_445762059128250025[8] = 0;
   out_445762059128250025[9] = 0;
   out_445762059128250025[10] = 1;
   out_445762059128250025[11] = 0;
   out_445762059128250025[12] = 0;
   out_445762059128250025[13] = 0;
   out_445762059128250025[14] = 0;
   out_445762059128250025[15] = 0;
   out_445762059128250025[16] = 0;
   out_445762059128250025[17] = 0;
   out_445762059128250025[18] = 0;
   out_445762059128250025[19] = 0;
   out_445762059128250025[20] = 1;
   out_445762059128250025[21] = 0;
   out_445762059128250025[22] = 0;
   out_445762059128250025[23] = 0;
   out_445762059128250025[24] = 0;
   out_445762059128250025[25] = 0;
   out_445762059128250025[26] = 0;
   out_445762059128250025[27] = 0;
   out_445762059128250025[28] = 0;
   out_445762059128250025[29] = 0;
   out_445762059128250025[30] = 1;
   out_445762059128250025[31] = 0;
   out_445762059128250025[32] = 0;
   out_445762059128250025[33] = 0;
   out_445762059128250025[34] = 0;
   out_445762059128250025[35] = 0;
   out_445762059128250025[36] = 0;
   out_445762059128250025[37] = 0;
   out_445762059128250025[38] = 0;
   out_445762059128250025[39] = 0;
   out_445762059128250025[40] = 1;
   out_445762059128250025[41] = 0;
   out_445762059128250025[42] = 0;
   out_445762059128250025[43] = 0;
   out_445762059128250025[44] = 0;
   out_445762059128250025[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_445762059128250025[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_445762059128250025[47] = -dt*stiffness_front*state[0]/state[1];
   out_445762059128250025[48] = -dt*stiffness_front*state[0]/state[1];
   out_445762059128250025[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_445762059128250025[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_445762059128250025[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_445762059128250025[52] = dt*stiffness_front*state[0]/state[1];
   out_445762059128250025[53] = -9.8100000000000005*dt;
   out_445762059128250025[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_445762059128250025[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_445762059128250025[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_445762059128250025[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_445762059128250025[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_445762059128250025[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_445762059128250025[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_445762059128250025[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_445762059128250025[62] = 0;
   out_445762059128250025[63] = 0;
   out_445762059128250025[64] = 0;
   out_445762059128250025[65] = 0;
   out_445762059128250025[66] = 0;
   out_445762059128250025[67] = 0;
   out_445762059128250025[68] = 0;
   out_445762059128250025[69] = 0;
   out_445762059128250025[70] = 1;
   out_445762059128250025[71] = 0;
   out_445762059128250025[72] = 0;
   out_445762059128250025[73] = 0;
   out_445762059128250025[74] = 0;
   out_445762059128250025[75] = 0;
   out_445762059128250025[76] = 0;
   out_445762059128250025[77] = 0;
   out_445762059128250025[78] = 0;
   out_445762059128250025[79] = 0;
   out_445762059128250025[80] = 1;
}
void h_25(double *state, double *unused, double *out_8430613736071952903) {
   out_8430613736071952903[0] = state[6];
}
void H_25(double *state, double *unused, double *out_122444631785307379) {
   out_122444631785307379[0] = 0;
   out_122444631785307379[1] = 0;
   out_122444631785307379[2] = 0;
   out_122444631785307379[3] = 0;
   out_122444631785307379[4] = 0;
   out_122444631785307379[5] = 0;
   out_122444631785307379[6] = 1;
   out_122444631785307379[7] = 0;
   out_122444631785307379[8] = 0;
}
void h_24(double *state, double *unused, double *out_5605880785707748486) {
   out_5605880785707748486[0] = state[4];
   out_5605880785707748486[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3365659058047226310) {
   out_3365659058047226310[0] = 0;
   out_3365659058047226310[1] = 0;
   out_3365659058047226310[2] = 0;
   out_3365659058047226310[3] = 0;
   out_3365659058047226310[4] = 1;
   out_3365659058047226310[5] = 0;
   out_3365659058047226310[6] = 0;
   out_3365659058047226310[7] = 0;
   out_3365659058047226310[8] = 0;
   out_3365659058047226310[9] = 0;
   out_3365659058047226310[10] = 0;
   out_3365659058047226310[11] = 0;
   out_3365659058047226310[12] = 0;
   out_3365659058047226310[13] = 0;
   out_3365659058047226310[14] = 1;
   out_3365659058047226310[15] = 0;
   out_3365659058047226310[16] = 0;
   out_3365659058047226310[17] = 0;
}
void h_30(double *state, double *unused, double *out_537674241187429544) {
   out_537674241187429544[0] = state[4];
}
void H_30(double *state, double *unused, double *out_4405251698342300819) {
   out_4405251698342300819[0] = 0;
   out_4405251698342300819[1] = 0;
   out_4405251698342300819[2] = 0;
   out_4405251698342300819[3] = 0;
   out_4405251698342300819[4] = 1;
   out_4405251698342300819[5] = 0;
   out_4405251698342300819[6] = 0;
   out_4405251698342300819[7] = 0;
   out_4405251698342300819[8] = 0;
}
void h_26(double *state, double *unused, double *out_3574460292631762229) {
   out_3574460292631762229[0] = state[7];
}
void H_26(double *state, double *unused, double *out_3619058687088748845) {
   out_3619058687088748845[0] = 0;
   out_3619058687088748845[1] = 0;
   out_3619058687088748845[2] = 0;
   out_3619058687088748845[3] = 0;
   out_3619058687088748845[4] = 0;
   out_3619058687088748845[5] = 0;
   out_3619058687088748845[6] = 0;
   out_3619058687088748845[7] = 1;
   out_3619058687088748845[8] = 0;
}
void h_27(double *state, double *unused, double *out_4790223121802273766) {
   out_4790223121802273766[0] = state[3];
}
void H_27(double *state, double *unused, double *out_6580015010142725730) {
   out_6580015010142725730[0] = 0;
   out_6580015010142725730[1] = 0;
   out_6580015010142725730[2] = 0;
   out_6580015010142725730[3] = 1;
   out_6580015010142725730[4] = 0;
   out_6580015010142725730[5] = 0;
   out_6580015010142725730[6] = 0;
   out_6580015010142725730[7] = 0;
   out_6580015010142725730[8] = 0;
}
void h_29(double *state, double *unused, double *out_1152773593548251416) {
   out_1152773593548251416[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3895020354027908635) {
   out_3895020354027908635[0] = 0;
   out_3895020354027908635[1] = 1;
   out_3895020354027908635[2] = 0;
   out_3895020354027908635[3] = 0;
   out_3895020354027908635[4] = 0;
   out_3895020354027908635[5] = 0;
   out_3895020354027908635[6] = 0;
   out_3895020354027908635[7] = 0;
   out_3895020354027908635[8] = 0;
}
void h_28(double *state, double *unused, double *out_4450317831725957783) {
   out_4450317831725957783[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8977419371097439209) {
   out_8977419371097439209[0] = 1;
   out_8977419371097439209[1] = 0;
   out_8977419371097439209[2] = 0;
   out_8977419371097439209[3] = 0;
   out_8977419371097439209[4] = 0;
   out_8977419371097439209[5] = 0;
   out_8977419371097439209[6] = 0;
   out_8977419371097439209[7] = 0;
   out_8977419371097439209[8] = 0;
}
void h_31(double *state, double *unused, double *out_8155419673787447014) {
   out_8155419673787447014[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4245266789322100321) {
   out_4245266789322100321[0] = 0;
   out_4245266789322100321[1] = 0;
   out_4245266789322100321[2] = 0;
   out_4245266789322100321[3] = 0;
   out_4245266789322100321[4] = 0;
   out_4245266789322100321[5] = 0;
   out_4245266789322100321[6] = 0;
   out_4245266789322100321[7] = 0;
   out_4245266789322100321[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_8748643186571750198) {
  err_fun(nom_x, delta_x, out_8748643186571750198);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1399865705584789996) {
  inv_err_fun(nom_x, true_x, out_1399865705584789996);
}
void car_H_mod_fun(double *state, double *out_7798893401188552426) {
  H_mod_fun(state, out_7798893401188552426);
}
void car_f_fun(double *state, double dt, double *out_2172951797253582140) {
  f_fun(state,  dt, out_2172951797253582140);
}
void car_F_fun(double *state, double dt, double *out_445762059128250025) {
  F_fun(state,  dt, out_445762059128250025);
}
void car_h_25(double *state, double *unused, double *out_8430613736071952903) {
  h_25(state, unused, out_8430613736071952903);
}
void car_H_25(double *state, double *unused, double *out_122444631785307379) {
  H_25(state, unused, out_122444631785307379);
}
void car_h_24(double *state, double *unused, double *out_5605880785707748486) {
  h_24(state, unused, out_5605880785707748486);
}
void car_H_24(double *state, double *unused, double *out_3365659058047226310) {
  H_24(state, unused, out_3365659058047226310);
}
void car_h_30(double *state, double *unused, double *out_537674241187429544) {
  h_30(state, unused, out_537674241187429544);
}
void car_H_30(double *state, double *unused, double *out_4405251698342300819) {
  H_30(state, unused, out_4405251698342300819);
}
void car_h_26(double *state, double *unused, double *out_3574460292631762229) {
  h_26(state, unused, out_3574460292631762229);
}
void car_H_26(double *state, double *unused, double *out_3619058687088748845) {
  H_26(state, unused, out_3619058687088748845);
}
void car_h_27(double *state, double *unused, double *out_4790223121802273766) {
  h_27(state, unused, out_4790223121802273766);
}
void car_H_27(double *state, double *unused, double *out_6580015010142725730) {
  H_27(state, unused, out_6580015010142725730);
}
void car_h_29(double *state, double *unused, double *out_1152773593548251416) {
  h_29(state, unused, out_1152773593548251416);
}
void car_H_29(double *state, double *unused, double *out_3895020354027908635) {
  H_29(state, unused, out_3895020354027908635);
}
void car_h_28(double *state, double *unused, double *out_4450317831725957783) {
  h_28(state, unused, out_4450317831725957783);
}
void car_H_28(double *state, double *unused, double *out_8977419371097439209) {
  H_28(state, unused, out_8977419371097439209);
}
void car_h_31(double *state, double *unused, double *out_8155419673787447014) {
  h_31(state, unused, out_8155419673787447014);
}
void car_H_31(double *state, double *unused, double *out_4245266789322100321) {
  H_31(state, unused, out_4245266789322100321);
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
