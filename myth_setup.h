#ifndef MYTV_SETUP
#define MYTV_SETUP

#include <vector>
// sound system
#include "/opt/mythtv-controller/fmodstudioapi20400linux/api/core/inc/fmod.hpp"
#include "/opt/mythtv-controller/fmodstudioapi20400linux/api/core/inc/fmod_errors.h"


const int MAXPRGLIST_ANTAL=200;
const int MAXCHANNEL_ANTAL=400;

struct tv_graber_config {
  int graberantal=25;
  int graberaktivnr=0;                                                          // active tvguide nr in list
  const char *graberland[35]={"None","North America","Netherlands","Spain","Israel","North America","Latin America (not working)","Osa 9/10","Europe tv (dk)","Sweden",
                              "Portugal (Not work)","France (Not work)","United Kingdom","Hungary/Romania (Not work)","Switzerland","Italy","Iceland (Not work)","Finland (Not work)","North America (need zip reg)","Tyrkiye",
                              "German speaking area","Danmark","Sweden","Argentina","France (reg req)","UK","schedulesdirect (reg req)"};
  const char *grabercmd[35]={"","tv_grab_na_dd","tv_grab_nl","tv_grab_es_laguiatv","tv_grab_il","tv_grab_na_tvmedia","tv_grab_dtv_la","tv_grab_fi","tv_grab_eu_dotmedia","tv_grab_se_swedb",
                            "tv_grab_pt_meo","tv_grab_fr","tv_grab_uk_bleb","tv_grab_huro","tv_grab_ch_search","tv_grab_it","tv_grab_is","tv_grab_fi_sv","tv_grab_na_dtv","tv_grab_tr",
                            "tv_grab_eu_egon","tv_grab_dk_dr","tv_grab_se_tvzon","tv_grab_ar","tv_grab_fr_kazer","tv_grab_uk_tvguide","tv_grab_zz_sdjson"};
};


struct configkeytype {
    char cmdname[8192]="";
    unsigned int scrnr=0;
};


const char tvguide_dat_filename[]="tvguide_channels.dat";


struct channel_list_struct {
  bool selected;
  char id[80];                                                                  // channel_list array used in setup graber
  char name[80];                                                                // channel_list array used in setup graber
  int ordernr;                                                                  // sort order nr
  bool changeordernr;                                                           // do change ordre nr (used in setup)
};


class channel_list_type {
  public:
    int antal;
    std::vector <channel_list_struct> channel_list={};
    channel_list_type();
};

//
// used for tv channel db config
//

class channel_configfile {
  private:
    static const int maxconfigfilesize=400;                                     // config for xmltv
    int configfilesize=0;                                                       // real size
    char configtext[400][80];                                                   // config settings
  public:
    channel_configfile();
    ~channel_configfile();
    int readgraber_configfile();                                                // read graber file
};


//
// used for rss db config of rss feeds
//

struct rss_stream_struct {
  std::string stream_name;
  std::string stream_url;
};

// class for edit rss feeds in setup menu

class rss_stream_class {
  private:
    std::vector <rss_stream_struct> rss_source_feed_vector;
    unsigned int antal;
    static const int maxantal=4000;                                                           // # of records do create
  public:
    int setup_select_linie=0;
    int load_rss_data();                              // loaddb
    int save_rss_data();                              // update db
    int streamantal() { return(rss_source_feed_vector.size()); }
    rss_stream_class();
    ~rss_stream_class();
    std::string get_stream_name_std(int nr);
    std::string get_stream_url_std(int nr);
    int set_stream_url(int nr,char *url);
    int set_stream_name(int nr,char *name);
};


// test
void showrss_list();
// create xml channel config file
int txmltvgraber_createconfig();
//
int load_channel_list_from_graber();
//
bool save_channel_list();
//
// int load_channel_list();
//
// void order_channel_list();
//
int order_channel_list_in_tvguide_db();
//
int killrunninggraber();
void showcoursornow(int cxpos,int cypos,int txtlength);
void show_setup_interface();
void show_setup_screen();
void show_setup_video();
void show_setup_sound();
void show_setup_sql();
void show_setup_tema();
void show_setup_network();
void show_setup_font(int aktiv);
void show_setup_keys();
void show_setup_wifi();
void show_setup_about();
void show_setup_tv_graber(int startofset);
void show_setup_rss(unsigned int startofset);                                   // rss reader setup
void show_wlan_networks(int valgtnr);
void show_setup_torrent();
int team_settings_load();

void drawVUMeter(float x, float y, float value,GLuint textureId);
void getLevels();
void render_uv();

void select_exe_functions_keys_name();
std::string select_language();
std::string select_system_resolution();
std::string select_screen_timeout();
std::string select_screen_mode();
std::string select_sound_output_device();
bool SetOutputDevice(FMOD::System* system, int deviceId);    
std::string select_exe_file();

class ip_info {
  public:
    std::string network_name;
    std::string network_ip;
};

// sound device info struct

struct outputdevices_struct {
  int id=-1;
  std::string outputdevice_name="";
  int sampleRate=0;
  FMOD_SPEAKERMODE speakerMode = FMOD_SPEAKERMODE_DEFAULT;
  int channels=0;
};

// fmod settings class.

class fmod_control {
  private:
    int numbersofsoundsystems=0;
  public:
    std::vector<outputdevices_struct> fmod_outputdevices;
    FMOD_SPEAKERMODE speakerMode = FMOD_SPEAKERMODE_DEFAULT;
    std::vector<std::string> fmod_plugins;                         // fmod plugins
    std::string outputdevices;
    int outputdevices_id;
};


#endif
