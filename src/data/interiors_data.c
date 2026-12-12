#include "building.h"

#include <stddef.h>

/* Room label tables (tile coordinates are interior-map tiles). */

static const RoomLabel C_LABELS[] = {
    {"Lobby", 2, 2},
    {"Serving Counter", 5, 5},
    {"Dining Hall", 14, 5},
    {"Kitchen", 26, 5},
    {"Storage", 26, 12},
};

static const RoomLabel E_LABELS[] = {
    {"Lobby", 2, 2},
    {"EEE Lab 1", 5, 5},
    {"EEE Lab 2", 17, 5},
    {"Equipment Room", 5, 12},
};

static const RoomLabel F_LABELS[] = {
    {"Lobby", 2, 2},
    {"Faculty Office A", 5, 5},
    {"Faculty Office B", 17, 5},
    {"Meeting Room", 11, 12},
};

static const RoomLabel G_LABELS[] = {
    {"Lobby", 2, 2},
    {"Computer Lab", 5, 5},
    {"Electronics Lab", 18, 5},
    {"Server Room", 18, 12},
};

static const RoomLabel H_LABELS[] = {
    {"Lobby", 2, 2},
    {"Textile Lab", 5, 5},
    {"Chemistry Lab", 18, 5},
    {"Store", 5, 12},
};

static const RoomLabel J_LABELS[] = {
    {"Lobby", 2, 2},
    {"Seminar Hall", 5, 5},
    {"Exam Room", 20, 5},
    {"Control Room", 20, 12},
};

static const RoomLabel K_LABELS[] = {
    {"Lobby", 2, 2},
    {"Admin Desk", 5, 5},
    {"Records", 18, 5},
    {"Principal Office", 18, 12},
};

static const RoomLabel L_LABELS[] = {
    {"Lobby", 2, 2},
    {"Law Classroom", 5, 5},
    {"Media Studio", 18, 5},
    {"Software Lab", 10, 12},
};

static const InteriorDef INTERIORS[] = {
    {'C', "Cafeteria (Hub)",            "assets/maps/interiors/C.txt", C_LABELS, (int)(sizeof(C_LABELS)/sizeof(C_LABELS[0]))},
    {'E', "EEE Labs",                    "assets/maps/interiors/E.txt", E_LABELS, (int)(sizeof(E_LABELS)/sizeof(E_LABELS[0]))},
    {'F', "Faculty Offices",             "assets/maps/interiors/F.txt", F_LABELS, (int)(sizeof(F_LABELS)/sizeof(F_LABELS[0]))},
    {'G', "Computer & Electronics Labs", "assets/maps/interiors/G.txt", G_LABELS, (int)(sizeof(G_LABELS)/sizeof(G_LABELS[0]))},
    {'H', "Textile & Chemistry Labs",    "assets/maps/interiors/H.txt", H_LABELS, (int)(sizeof(H_LABELS)/sizeof(H_LABELS[0]))},
    {'J', "Seminar & Exam Block",        "assets/maps/interiors/J.txt", J_LABELS, (int)(sizeof(J_LABELS)/sizeof(J_LABELS[0]))},
    {'K', "Administration",              "assets/maps/interiors/K.txt", K_LABELS, (int)(sizeof(K_LABELS)/sizeof(K_LABELS[0]))},
    {'L', "Law, Media & Software Labs",  "assets/maps/interiors/L.txt", L_LABELS, (int)(sizeof(L_LABELS)/sizeof(L_LABELS[0]))},
};

const InteriorDef *interior_def_get(char building_id) {
    for (int i = 0; i < (int)(sizeof(INTERIORS) / sizeof(INTERIORS[0])); i++) {
        if (INTERIORS[i].building_id == building_id) return &INTERIORS[i];
    }
    return NULL;
}

const InteriorDef *interior_def_all(int *out_count) {
    if (out_count) *out_count = (int)(sizeof(INTERIORS) / sizeof(INTERIORS[0]));
    return INTERIORS;
}
