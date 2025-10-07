#include <errno.h>
#include <getopt.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// /!\ ATTENTION : vous devez garder ces deux include dans votre code.
// Ils remplacent <endian.h> et <semaphore.h> pour fournir une compatibilite
// avec macOS.
#include "include/portable_endian.h"
#include "include/portable_semaphore.h"

#include "headers/bellman_ford.h"
#include "headers/file_reading.h"
#include "headers/get.h"
#include "time.h"

typedef struct {
    FILE *input_file;
    FILE *output_stream;
    uint8_t nb_threads;
    bool verbose;
} args_t;

void usage(char *prog_name) {
    fprintf(stderr, "UTILISATION:\n");
    fprintf(stderr, "    %s [OPTIONS] input_file\n", prog_name);
    fprintf(stderr,
            "    input_file: chemin vers le fichier d'instance representant le "
            "graphe a traiter.\n");
    fprintf(
        stderr,
        "    -f output_file: chemin vers le fichier qui contiendra le resultat "
        "de programme, au format specifie dans l'enonce. Defaut : stdout.\n");
    fprintf(stderr,
            "    -n n_threads: nombre de threads de calcul executant "
            "l'algorithme de plus court chemin. Defaut : 4.\n");
    fprintf(stderr,
            "    -v: autorise les messages de debug. Si ce n'est pas active, "
            "aucun message de ce type ne peut etre affiche, excepte les "
            "messages d'erreur en cas d'echec. Defaut : false.\n");
}

int parse_args(args_t *args, int argc, char *argv[]) {
    memset(args, 0, sizeof(args_t));

    // Valeurs pas defaut pour les arguments.
    args->nb_threads = 4;
    args->verbose = false;
    args->output_stream = stdout;
    args->input_file = NULL;
    int opt;
    while ((opt = getopt(argc, argv, "hn:vf:")) != -1) {
        switch (opt) {
            case 'n':
                args->nb_threads = atoi(optarg);
                if (args->nb_threads == 0) {
                    fprintf(stderr,
                            "Le nombre de threads de calcul doit etre superieur a 0 ! Recu : %s\n",
                            optarg);
                    return -1;
                }
                break;
            case 'v':
                args->verbose = true;
                break;
            case 'f':
#ifdef LEPL1503_USE_HEADER_INSTANCE
                fprintf(stderr,
                        "Vous utilisez un fichier header comme instance de "
                        "graphe. Cela annule l'utilisation de l'argument donne "
                        "par -f. Veuillez retirer l'include au header si ce "
                        "n'est pas le comportement desire.\n");
                break;
#endif  // LEPL1503_USE_HEADER_INSTANCE
                args->output_stream = fopen(optarg, "w+");
                if (args->output_stream == NULL) {
                    fprintf(stderr,
                            "Impossible to open the output file %s: %s\n",
                            optarg, strerror(errno));
                    return -1;
                }
                break;
            case '?':
            case 'h':
                usage(argv[0]);
                return 1;
            default:
                usage(argv[0]);
                return -1;
        }
    }

#ifdef LEPL1503_USE_HEADER_INSTANCE
    fprintf(stderr,
            "Vous utilisez un fichier header comme instance de "
            "graphe. Cela annule l'utilisation du fichier d'instance en entree "
            "donne en argument. Veuillez retirer l'include au header si ce "
            "n'est pas le comportement desire.\n");
#else
    if (optind == argc) {
        fprintf(stderr,
                "Vous devez fournir un fichier d'instance en entree !\n");
        return -1;
    }

    if (NULL == (args->input_file = fopen(argv[optind], "r"))) {
        fprintf(stderr,
                "Impossible d'ouvrir le fichier qui contient l'instance de graphe %s: %s\n",
                argv[optind], strerror(errno));
        return -1;
    }
#endif  // LEPL1503_USE_HEADER_INSTANCE

    return 0;
}

int main(int argc, char *argv[]) {
    // pthread_t nb_thread[4]
    args_t args;
    int err = parse_args(&args, argc, argv);
    if (err == -1) {
        exit(EXIT_FAILURE);
    } else if (err == 1) {
        exit(EXIT_SUCCESS);
    }

    // Read input file
    struct file_contents* contents = read_binary(args.input_file);
    if (contents == NULL) {
        printf("Erreur lors de la lecture du fichier binaire \n");
        return 0;
    }

    // Get nodes and links count
    int32_t* n_e = get_file_infos(contents->bin, 4);
    if (n_e == NULL) {
        printf("Erreur lors de l'obtention des informations du graph \n");
        free_file_contents(contents);
        return 0;
    }

    // Get graph reading
    int32_t** arr = read_graph(contents->bin, 4);
    if (arr == NULL) {
        printf("Erreur lors de la lecture du graph \n");
        free_file_contents(contents);
        free(n_e);
        return 0;
    }

    // Ecriture fichier de sortie 1/2
    if (args.output_stream != stdout) {
        // Nombre de nodes dans le graph 
        uint32_t nombre_nodes = htobe32((uint32_t)n_e[0]);
        fwrite(&nombre_nodes,sizeof(uint32_t),1,args.output_stream);
    }else{
        // Print nodes, links and graph to stdout
        printf("Nombre de noeuds: %d\nLinks: %d\n", n_e[0], n_e[1]);
        for (int i = 0; i < n_e[1]; i = i + 1) {
            for (int k = 0; k < 3; k = k + 1) {
                printf("%d ", arr[i][k]);
            }
            printf("\n");
        }
        printf("\n");
        }

    //clock_t begin = clock();
    for (int s = 0; s < n_e[0]; s = s + 1) {

        // 3 fonctions principal
        struct ford_return* ford = bellman_ford(arr, s, 1, n_e[1], n_e[0]);
        if (ford == NULL) {
            free_file_contents(contents);
            free(n_e);
            return 0;            
        }
        struct maximum* getmax = get_max(ford->dist, n_e[0], s);
        if (getmax == NULL) {
            free_ford_return(ford);
            free_file_contents(contents);
            free(n_e);
            return 0;            
        }
        struct get_path_struct* res = get_path(getmax->max_node, s, ford->path, n_e[0]);
        if (res == NULL) {
            free_ford_return(ford);
            free_file_contents(contents);
            free(n_e);
            free(getmax);
            return 0;               
        }
        // Ecritue dans le fichier de sortie 2/2
        if (args.output_stream != stdout) {
            /*
            L’identifiant du nœud source, s. Cette valeur est un entier non-signé encodé sur 32 bits.
            */
            uint32_t source = htobe32((uint32_t)s);
            fwrite(&source,sizeof(uint32_t),1,args.output_stream);

            /*
            L’identifiant du nœud destination, v du plus court chemin le plus long depuis s. Cette valeur est
            un entier non-signé encodé sur 32 bits. S’il n’existe pas de plus court chemin depuis s 6, cette
            valeur vaut s.
            */
            uint32_t destination_node = htobe32((uint32_t)getmax->max_node);
            fwrite(&destination_node,sizeof(uint32_t),1,args.output_stream);

            /*
            Le poids de ce plus court chemin, cs,v. Cette valeur est un entier signé encodé sur 64 bits. S’il
            n’existe pas de plus court chemin depuis s, cette valeur vaut 0.
            */
            int64_t poids_chemin = htobe64((int64_t)getmax->max_cost);
            fwrite(&poids_chemin,sizeof(int64_t),1,args.output_stream);

            /*
            Le nombre de nœuds que traverse ce plus court chemin (|Vs,v|), incluant s et v. Cette valeur est
            un entier non-signé encodé sur 32 bits. S’il n’existe pas de plus court chemin depuis s, cette
            valeur vaut 1.
            */
            uint32_t nombre_node_traverse = htobe32((uint32_t)res->len);
            fwrite(&nombre_node_traverse,sizeof(uint32_t),1,args.output_stream);

            /*
            Chemin 
            */
            for (int i = 0; i < res->len; i++)
            {
                uint32_t temp = htobe32((uint32_t)res->buffer[i]);
                fwrite(&temp,sizeof(uint32_t),1,args.output_stream);
            }
        }
        // Si pas de fichier de sortie on print les infos
        else{

            printf("Source : %d \n", s);
            printf("Distances : ");
            for (size_t i = 0; i < n_e[0]; i++)
            {
                printf("%d ", ford->dist[i]);
            }
            printf("\n");

            printf("Path : ");
            for (int i = 0; i < n_e[0]; i++)
            {
                printf("%d ",ford->path[i]);
            }
            printf("\n");
            
            printf("Destination : %d\n", getmax->max_node);
            printf("cout : %d\n",getmax->max_cost);
            printf("Nombre de noeuds : %d\n",res->len);

            printf("chemin : ");
            for (size_t i = 0; i < res->len; i++)
            {
                printf("%d ",res->buffer[i]);
            }
            printf("\n\n");
        }

        // Free memory
        free(res->buffer);
        free(res);
        free(getmax);
        free_ford_return(ford);
    }

    // Free memory
    free_matrix(arr, n_e[1]);
    free(n_e);
    free_file_contents(contents);

    if (args.output_stream != stdout) {
        fclose(args.output_stream);
    }
    //clock_t end = clock();
    //double time_spent = (double)(end - begin) / CLOCKS_PER_SEC;
    //printf("Time spent: %f\n", time_spent);
    return 0;
}
