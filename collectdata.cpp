#include "collectdata.h"
#include "MGraph.h"
#include <sqlite3.h>
#include <iostream>
#include <set>
#include <cmath>
#include <QString>
#include <QDebug>
#include <limits>

using namespace std;
    //read data from the database and store to the Graph

void collectData(MGraph &G) {
    //declare a pointer in the type of sqlite3 to connect the database
    sqlite3* db;

    //open the SQL database document named as campusdatabase.db
    int rb = sqlite3_open("/Users/administrator/Desktop/Navigation/campusdatabase.db", &db);

    // declare a pointer stmt in the type of sqlite3
    sqlite3_stmt* stmt;

    //define a SQL query string query to select the data of from columns site, longitude and latitude in locations
    string query = "SELECT site,longitude,latitude,yLabel,xLabel FROM campus";

    //compile query into SQL codes，store the outcome into stmt
    int rc = sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr);

    int index = 0;
    //check whether returned outcome，if so，return SQLITE_ROW，continue the loop。
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        // read data from database
        const char *name =
            reinterpret_cast<const char *>(sqlite3_column_text(stmt, 0));
        double longitude = sqlite3_column_double(stmt, 1);
        double latitude = sqlite3_column_double(stmt, 2);
        int yLabel = sqlite3_column_int(stmt, 3);
        int xLabel = sqlite3_column_int(stmt, 4);
        /*get the 0th column in locations (name)，
         * convert to strings of the type const char*
         * get the longitude and latitude，
         * convert to double and store to longitude and latitude */

        //store to MGraph
        G.vexs[index] = name;
        G.vexx[index] = longitude;
        G.vexy[index] = latitude;
        G.xLabel[index] = xLabel;
        G.yLabel[index] = yLabel;
        index++;
    }
    sqlite3_finalize(stmt);
    sqlite3_close(db);
}

//calculate distance using longitude and latitude
double distance(double lat1, double lat2, double lon1, double lon2) {
    const double R = 6371000; // radius of earth (m)
    // convert longitude and latitude to radius
    double lat1_rad = lat1 * M_PI / 180.0;
    double lon1_rad = lon1 * M_PI / 180.0;
    double lat2_rad = lat2 * M_PI / 180.0;
    double lon2_rad = lon2 * M_PI / 180.0;

    // difference
    double dlat = lat2_rad - lat1_rad;
    double dlon = lon2_rad - lon1_rad;

    // Haversine
    double a = pow(sin(dlat / 2), 2) + cos(lat1_rad) * cos(lat2_rad) * pow(sin(dlon / 2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    // calculate distance
    return R * c;
}

void fillGraph(MGraph &G){
    // read data from the database and store to G
    collectData(G);

    //undirected graph，assign true to the locations connected by campus bus

    //initialize as false
    for(int i=0; i<49; i++)
        for(int j=0; j<49; j++)
        {
            G.campusBus[i][j]=false;
        }

    //staff residence7-muse3-sports hall36
    G.campusBus[39][40] = G.campusBus[40][39] = true;
    G.campusBus[39][41] = G.campusBus[41][39] = true;
    //line 1
    //sports hall36-daoyuan23-TeachingD18-TX14
    G.campusBus[41][42] = G.campusBus[42][41] = true;
    G.campusBus[42][43] = G.campusBus[43][42] = true;
    G.campusBus[43][44] = G.campusBus[44][43] = true;
    G.campusBus[44][45] = G.campusBus[45][44] = true;

    //line 2
    //sports hall36-（student center20-shaw west30）-library19 partially directed
    G.campusBus[41][46] = true;
    G.campusBus[46][48] = true;
    G.campusBus[48][47] = true;
    G.campusBus[47][41] = true;

    //distance between locations
    for (int i = 0; i < 49; i++){ // initialize path length
        for (int j = 0; j < 49; j++) {
            if (i == j)
                G.arcs[i][j] = 0;
            else
                G.arcs[i][j] = INFINITY;
        }
    }

    //divide locations into different sets
    set<string> locationSet_1;
    set<string> locationSet_2;
    set<string> locationSet_3;
    set<string> locationSet_4;

    //1st set：upper campus except what in set2
    locationSet_1.insert(G.vexs[6]);
    locationSet_1.insert(G.vexs[7]);
    locationSet_1.insert(G.vexs[8]);
    locationSet_1.insert(G.vexs[9]);

    //2nd set：harmonia、ling、diligentia、muse、service center
    locationSet_2.insert(G.vexs[0]);
    locationSet_2.insert(G.vexs[1]);
    locationSet_2.insert(G.vexs[2]);
    locationSet_2.insert(G.vexs[3]);
    locationSet_2.insert(G.vexs[4]);

    //3rd set
    for(int i = 23;i<=38;i++){
        //west gate and old south gate
        if(i!=37&&i!=26&&i!=32){
            locationSet_3.insert(G.vexs[i]);
        }
    }

    //4th set
    for(int i = 10;i<=23;i++){
        //east gate
        if(i!=10){
            locationSet_4.insert(G.vexs[i]);
        }
    }
    //new south gate
    locationSet_4.insert(G.vexs[32]);


    for (int i = 0; i < 39; i++){
        for(int j = 0; j < 39; j++){
            if(i==j)
                G.arcs[i][j]=0;
            else{
                //all in set1
                if(locationSet_1.find(G.vexs[i]) != locationSet_1.end() && locationSet_1.find(G.vexs[j]) != locationSet_1.end()){
                    G.arcs[i][j] = G.arcs[j][i] = distance(G.vexy[i],G.vexy[j],G.vexx[i],G.vexx[j])*2.477;
                }
                //all in set2
                else if(locationSet_2.find(G.vexs[i]) != locationSet_2.end() && locationSet_2.find(G.vexs[j]) != locationSet_2.end()){
                    G.arcs[i][j] = G.arcs[j][i] = distance(G.vexy[i],G.vexy[j],G.vexx[i],G.vexx[j])*1.5;
                }
            }
        }
    }

    // Enable typical pts
    for (int i = 0; i < 39; i++) {
        for (int j = i; j < 39; j++) {
            // set1
            if(locationSet_1.find(G.vexs[i]) != locationSet_1.end() && locationSet_1.find(G.vexs[j]) != locationSet_1.end()){
                G.arcs[7][9] = G.arcs[9][7] = INFINITY;
                G.arcs[6][9] = G.arcs[9][6] = INFINITY;
            }
            // set2
            else if(locationSet_2.find(G.vexs[i]) != locationSet_2.end() && locationSet_2.find(G.vexs[j]) != locationSet_2.end()){
                if (i == 0) {
                    G.arcs[0][1] = G.arcs[1][0] = INFINITY;
                    G.arcs[0][2] = G.arcs[2][0] = INFINITY;
                    G.arcs[0][3] = G.arcs[3][0] = INFINITY;
                    G.arcs[0][4] = G.arcs[4][0] = INFINITY;
                } else if (i == 1) {
                    G.arcs[1][4] = G.arcs[4][1] = INFINITY;
                    G.arcs[1][2] = G.arcs[2][1] = INFINITY;
                }
            }
            // set3
            else if(locationSet_3.find(G.vexs[i]) != locationSet_3.end() && locationSet_3.find(G.vexs[j]) != locationSet_3.end()){
                G.arcs[23][26] = G.arcs[26][23] = distance(G.vexy[23],G.vexy[26],G.vexx[23],G.vexx[26])*1.87;
                G.arcs[23][33] = G.arcs[33][23] = distance(G.vexy[23],G.vexy[33],G.vexx[23],G.vexx[33])*1.87;

                G.arcs[24][25] = G.arcs[25][24] = distance(G.vexy[24],G.vexy[25],G.vexx[24],G.vexx[25])*1.87;
                G.arcs[24][29] = G.arcs[29][24] = distance(G.vexy[24],G.vexy[29],G.vexx[24],G.vexx[29])*1.87;
                G.arcs[24][31] = G.arcs[31][24] = distance(G.vexy[24],G.vexy[31],G.vexx[24],G.vexx[31])*1.87;

                G.arcs[25][33] = G.arcs[33][25] = distance(G.vexy[25],G.vexy[33],G.vexx[25],G.vexx[33])*1.87;

                G.arcs[26][33] = G.arcs[33][26] = distance(G.vexy[26],G.vexy[33],G.vexx[26],G.vexx[33])*1.87;

                G.arcs[27][28] = G.arcs[28][27] = distance(G.vexy[27],G.vexy[28],G.vexx[27],G.vexx[28])*1.87;
                G.arcs[27][29] = G.arcs[29][27] = distance(G.vexy[27],G.vexy[29],G.vexx[27],G.vexx[29])*1.87;

                G.arcs[28][31] = G.arcs[31][28] = distance(G.vexy[28],G.vexy[31],G.vexx[28],G.vexx[31])*1.87;
                G.arcs[28][33] = G.arcs[33][28] = distance(G.vexy[28],G.vexy[33],G.vexx[28],G.vexx[33])*1.87;

                G.arcs[29][31] = G.arcs[31][29] = distance(G.vexy[29],G.vexy[31],G.vexx[29],G.vexx[31])*1.87;

                G.arcs[30][31] = G.arcs[31][30] = distance(G.vexy[30],G.vexy[31],G.vexx[30],G.vexx[31])*1.87;

                G.arcs[33][36] = G.arcs[36][33] = distance(G.vexy[33],G.vexy[36],G.vexx[33],G.vexx[36])*1.87;

                G.arcs[34][35] = G.arcs[35][34] = distance(G.vexy[34],G.vexy[35],G.vexx[34],G.vexx[35])*1.87;
                G.arcs[34][38] = G.arcs[38][34] = distance(G.vexy[34],G.vexy[38],G.vexx[34],G.vexx[38])*1.87;

                G.arcs[35][36] = G.arcs[36][35] = distance(G.vexy[35],G.vexy[36],G.vexx[35],G.vexx[36])*1.87;
            }
            // set4
            else if(locationSet_4.find(G.vexs[i]) != locationSet_4.end() && locationSet_4.find(G.vexs[j]) != locationSet_4.end()){
                G.arcs[11][12] = G.arcs[12][11] = distance(G.vexy[11],G.vexy[12],G.vexx[11],G.vexx[12])*1.5;
                G.arcs[11][13] = G.arcs[13][11] = distance(G.vexy[11],G.vexy[13],G.vexx[11],G.vexx[13])*1.5;
                G.arcs[11][14] = G.arcs[14][11] = distance(G.vexy[11],G.vexy[14],G.vexx[11],G.vexx[14])*1.5;

                G.arcs[12][13] = G.arcs[13][12] = distance(G.vexy[12],G.vexy[13],G.vexx[12],G.vexx[13])*1.5;

                G.arcs[13][15] = G.arcs[15][13] = distance(G.vexy[13],G.vexy[15],G.vexx[13],G.vexx[15])*1.5;
                G.arcs[13][16] = G.arcs[16][13] = distance(G.vexy[13],G.vexy[16],G.vexx[13],G.vexx[16])*1.5;
                G.arcs[13][19] = G.arcs[19][13] = distance(G.vexy[13],G.vexy[19],G.vexx[13],G.vexx[19])*1.5;
                G.arcs[13][32] = G.arcs[32][13] = distance(G.vexy[13],G.vexy[32],G.vexx[13],G.vexx[32])*1.5;

                G.arcs[14][15] = G.arcs[15][14] = distance(G.vexy[14],G.vexy[15],G.vexx[14],G.vexx[15])*1.5;

                G.arcs[15][16] = G.arcs[16][15] = distance(G.vexy[15],G.vexy[16],G.vexx[15],G.vexx[16])*1.5;
                G.arcs[15][19] = G.arcs[19][15] = distance(G.vexy[15],G.vexy[19],G.vexx[15],G.vexx[19])*1.5;
                G.arcs[15][32] = G.arcs[32][15] = distance(G.vexy[15],G.vexy[32],G.vexx[15],G.vexx[32])*1.5;

                G.arcs[16][17] = G.arcs[17][16] = distance(G.vexy[16],G.vexy[17],G.vexx[16],G.vexx[17])*1.5;
                G.arcs[16][19] = G.arcs[17][19] = distance(G.vexy[16],G.vexy[19],G.vexx[16],G.vexx[19])*1.5;
                G.arcs[16][32] = G.arcs[17][32] = distance(G.vexy[16],G.vexy[32],G.vexx[16],G.vexx[32])*1.5;

                G.arcs[17][18] = G.arcs[18][17] = distance(G.vexy[17],G.vexy[18],G.vexx[17],G.vexx[18])*1.5;

                G.arcs[18][20] = G.arcs[20][18] = distance(G.vexy[18],G.vexy[20],G.vexx[18],G.vexx[20])*1.5;
                G.arcs[18][21] = G.arcs[21][18] = distance(G.vexy[18],G.vexy[21],G.vexx[18],G.vexx[21])*1.5;

                G.arcs[19][20] = G.arcs[20][19] = distance(G.vexy[19],G.vexy[20],G.vexx[19],G.vexx[20])*1.5;
                G.arcs[19][21] = G.arcs[21][19] = distance(G.vexy[19],G.vexy[21],G.vexx[19],G.vexx[21])*1.5;

                G.arcs[20][21] = G.arcs[21][20] = distance(G.vexy[20],G.vexy[21],G.vexx[20],G.vexx[21])*1.5;

                G.arcs[21][22] = G.arcs[22][21] = distance(G.vexy[21],G.vexy[22],G.vexx[21],G.vexx[22])*1.5;
            }
        }
    }

    //set3 to set4
    //Shaw east-student center old library-tuhuilong
    G.arcs[24][22] = G.arcs[22][24] = distance(G.vexy[24],G.vexy[22],G.vexx[24],G.vexx[22])*1.25;
    G.arcs[31][20] = G.arcs[20][31] = distance(G.vexy[20],G.vexy[31],G.vexx[20],G.vexx[31])*1.25;


    //boarders
    //west gate-track and field
    G.arcs[37][38] = G.arcs[38][37] = distance(G.vexy[37],G.vexy[38],G.vexx[37],G.vexx[38])*1.5;
    //old south gate-daoyuan
    G.arcs[26][23] = G.arcs[23][26] = distance(G.vexy[26],G.vexy[23],G.vexx[23],G.vexx[26])*1.87;
    //east gate-liwen hall
    G.arcs[10][11] = G.arcs[11][10] = distance(G.vexy[10],G.vexy[11],G.vexx[10],G.vexx[11])*1.5;
    // north gate-service center
    G.arcs[4][5] = G.arcs[5][4] = distance(G.vexy[4], G.vexy[5], G.vexx[4], G.vexx[5])*1.5;

    // Campus shuttle bus line
    // Location->bus stop

    G.arcs[7][40] = G.arcs[40][7] = 160.0;
    G.arcs[4][40] = G.arcs[40][4] = 237.0;
    G.arcs[5][40] = G.arcs[40][5] = 301.0;
    G.arcs[3][39] = G.arcs[39][3] = 72.0;
    G.arcs[2][39] = G.arcs[39][2] = 152.0;
    G.arcs[1][39] = G.arcs[39][1] = 18.0;
    G.arcs[0][39] = G.arcs[39][0] = 41.0;
    G.arcs[35][41] = G.arcs[41][35] = 43.1;
    G.arcs[36][41] = G.arcs[41][36] = 43.0;
    // G.arcs[23][42] = G.arcs[42][23] = 104.0;
    G.arcs[24][42] = G.arcs[42][24] = 156.0;
    G.arcs[18][43] = G.arcs[43][18] = 201.0;
    G.arcs[14][44] = G.arcs[44][14] = 74.0;
    G.arcs[12][45] = G.arcs[45][12] = 40.0;
    G.arcs[11][44] = G.arcs[44][11] = 86.0;
    G.arcs[11][45] = G.arcs[45][11] = 137.0;
    G.arcs[20][46] = G.arcs[46][20] = 75.0;
    G.arcs[30][47] = G.arcs[47][30] = 60.0;
    G.arcs[31][47] = G.arcs[47][31] = 91.0;
    G.arcs[19][48] = G.arcs[48][19] = 191.0;
    G.arcs[13][48] = G.arcs[48][13] = 162.0;
    G.arcs[13][45] = G.arcs[45][13] = 214.0;

    // Staff Residence -> Muse -> Sports Center
    G.arcs[39][40] = G.arcs[40][39] = 404.0;
    G.arcs[39][41] = G.arcs[41][39] = 1293.0;

    // Sports Center -> DY -> TD -> TX
    G.arcs[41][42] = G.arcs[42][41] = 323.0;
    G.arcs[42][43] = G.arcs[43][42] = 207.0;
    G.arcs[43][44] = G.arcs[44][43] = 485.0;
    G.arcs[44][45] = G.arcs[45][44] = 225.0;

    // Sports Center -> Students Center -> Lib / Lib -> Shaw -> Sports Center
    G.arcs[41][46] = 501.0;
    G.arcs[46][48] = 191.0;
    G.arcs[48][47] = 338.0;
    G.arcs[47][41] = 354.0;
}
