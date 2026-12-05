#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_996140235671866823);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4903132291590892772);
void pose_H_mod_fun(double *state, double *out_8525890027988711082);
void pose_f_fun(double *state, double dt, double *out_4666706921186865905);
void pose_F_fun(double *state, double dt, double *out_253129372500992976);
void pose_h_4(double *state, double *unused, double *out_3753426107287910363);
void pose_H_4(double *state, double *unused, double *out_6706191302082414221);
void pose_h_10(double *state, double *unused, double *out_891063394156909480);
void pose_H_10(double *state, double *unused, double *out_1961639265301712506);
void pose_h_13(double *state, double *unused, double *out_736819841080804156);
void pose_H_13(double *state, double *unused, double *out_8528278946294804594);
void pose_h_14(double *state, double *unused, double *out_6902843777528270382);
void pose_H_14(double *state, double *unused, double *out_7777311915287652866);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}