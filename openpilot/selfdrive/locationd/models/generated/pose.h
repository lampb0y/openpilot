#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_773370671703603838);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8953554030078565834);
void pose_H_mod_fun(double *state, double *out_7781934983198020357);
void pose_f_fun(double *state, double dt, double *out_4907348109818670265);
void pose_F_fun(double *state, double dt, double *out_1881850016715199508);
void pose_h_4(double *state, double *unused, double *out_4719512161004490677);
void pose_H_4(double *state, double *unused, double *out_231661059483900794);
void pose_h_10(double *state, double *unused, double *out_7531935955017829575);
void pose_H_10(double *state, double *unused, double *out_2577047327031932695);
void pose_h_13(double *state, double *unused, double *out_150690856068139278);
void pose_H_13(double *state, double *unused, double *out_3443934884816233595);
void pose_h_14(double *state, double *unused, double *out_815515752924115973);
void pose_H_14(double *state, double *unused, double *out_2851127372811471502);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}