#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2073371626948957855);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3644757065270032966);
void pose_H_mod_fun(double *state, double *out_7460425097286215429);
void pose_f_fun(double *state, double dt, double *out_1134252718308190404);
void pose_F_fun(double *state, double dt, double *out_5487297800660641302);
void pose_h_4(double *state, double *unused, double *out_3652257176192454498);
void pose_H_4(double *state, double *unused, double *out_8658372579169113533);
void pose_h_10(double *state, double *unused, double *out_2149174133964093768);
void pose_H_10(double *state, double *unused, double *out_13221547140545076);
void pose_h_13(double *state, double *unused, double *out_1226801577664685732);
void pose_H_13(double *state, double *unused, double *out_2177740286223737154);
void pose_h_14(double *state, double *unused, double *out_8645319870236688936);
void pose_H_14(double *state, double *unused, double *out_5575584146873741237);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}