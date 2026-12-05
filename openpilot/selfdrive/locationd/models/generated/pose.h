#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_829330493104737677);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3515609263712637858);
void pose_H_mod_fun(double *state, double *out_5693198779580731615);
void pose_f_fun(double *state, double dt, double *out_8329909989266381778);
void pose_F_fun(double *state, double dt, double *out_320796890876582988);
void pose_h_4(double *state, double *unused, double *out_6851446354352656832);
void pose_H_4(double *state, double *unused, double *out_4495251297697833511);
void pose_h_10(double *state, double *unused, double *out_4358897524763112548);
void pose_H_10(double *state, double *unused, double *out_7546957950708184944);
void pose_h_13(double *state, double *unused, double *out_9136662130286837235);
void pose_H_13(double *state, double *unused, double *out_1282977472365500710);
void pose_h_14(double *state, double *unused, double *out_1703892510582778140);
void pose_H_14(double *state, double *unused, double *out_7578039729993205807);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}