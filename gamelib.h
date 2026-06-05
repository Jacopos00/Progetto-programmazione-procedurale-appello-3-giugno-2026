void imposta_gioco();
void gioca();
void termina_gioco();
void crediti();

typedef enum Mondo {Mondo_Reale = 0, Soprasotto = 1} Mondo;
typedef enum Tipo_oggetto {nessun_oggetto, bicicletta, maglietta_fuocoinferno, bussola, schitarrata_metallica} Tipo_oggetto;
typedef enum Tipo_nemico {nessun_nemico, billi, democane, demotorzone} Tipo_nemico;
typedef enum Tipo_zona {bosco, scuola, laboratorio, caverna, strada, giardino, supermercato, centrale_elettrica, deposito_abbandonato, stazione_polizia} Tipo_zona;
typedef enum boolean {F = 0, T = 1} boolean;

typedef struct Giocatore {
    char nome_giocatore[20];
    enum Mondo mondo;
    struct Zona_mondoreale* pos_mondoreale;
    struct Zona_soprasotto* pos_soprasotto;
    unsigned char attacco_psichico;
    unsigned char difesa_psichica;
    unsigned char fortuna;
    enum Tipo_oggetto zaino[3];
} Giocatore;

typedef struct Zona_mondoreale {
    struct Zona_mondoreale* avanti;
    struct Zona_mondoreale* indietro;
    struct Zona_soprasotto* link_soprasotto;
    enum Tipo_zona tipo;
    enum Tipo_nemico tipo_nemico;
    enum Tipo_oggetto oggetto;
    boolean presenza_nemico;
    struct Nemico_zona* nemico_zona;
} Zona_mondoreale;

typedef struct Zona_soprasotto {
    struct Zona_soprasotto* avanti;
    struct Zona_soprasotto* indietro;
    struct Zona_mondoreale* link_mondoreale;
    enum Tipo_zona tipo;
    enum Tipo_nemico tipo_nemico;
    boolean presenza_nemico;
    struct Nemico_zona* nemico_zona;
} Zona_soprasotto;

typedef struct Nemico_zona {
    char nome_nemico[20];
    unsigned char attacco_psichico;
    unsigned char difesa_psichica;
    unsigned char fortuna;
} Nemico_zona;
