#include <errno.h>
#include <getopt.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

// /!\ ATTENTION : vous devez garder ces deux include dans votre code.
// Ils remplacent <endian.h> et <semaphore.h> pour fournir une compatibilite
// avec macOS.

// portable_endian.h pas nécessaire
// car binary_to_int() fait le même boulot
#include "include/portable_endian.h"
#include "include/portable_semaphore.h"

// Il faut inclure les headers et non les fichiers c
// Compiler avec:
// gcc -o sp.o ./src/bellman_ford.c ./src/file_reading.c ./src/get.c
// pour Valgrind remplacer le flag -o par -g
#include "headers_mt/bellman_ford_mt.h"
#include "headers_mt/get_mt.h"
#include "headers/file_reading.h"
#include "headers/get.h"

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

    // Parse args
    args_t args;
    int err = parse_args(&args, argc, argv);
    if (err == -1) {
        exit(EXIT_FAILURE);
    } else if (err == 1) {
        exit(EXIT_SUCCESS);
    }

    // Init threads
    pthread_t threads[args.nb_threads];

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

    struct ford_inputs_s inputs_bf[args.nb_threads];

    int32_t** dist = init_matrix(n_e[0], n_e[0]);
    if (dist == NULL) {
        free_matrix(arr, n_e[1]);
        free(n_e);
        free_file_contents(contents);
        return 0;
    }
    int32_t** path = init_matrix(n_e[0], n_e[0]);
    if (path == NULL) {
        free_matrix(arr, n_e[1]);
        free(n_e);
        free_file_contents(contents);
        free_matrix(dist, n_e[0]);
        return 0;
    }

    for (int i = 0; i < n_e[0]; i = i + 1) {
        for (int j = 0; j < n_e[0]; j = j + 1) {
            dist[i][j] = INT_MAX;
            path[i][j] = -1;
        }
        dist[i][i] = 0;
    }

    for (int t_id = 0; t_id < args.nb_threads; t_id = t_id + 1) {
        inputs_bf[t_id].verbose = args.verbose;
        inputs_bf[t_id].dist = dist;
        inputs_bf[t_id].path = path;
        inputs_bf[t_id].links_list = arr;
        inputs_bf[t_id].nb_nodes = n_e[0];
        inputs_bf[t_id].nb_links = n_e[1];
        inputs_bf[t_id].start = t_id*(n_e[0]/args.nb_threads);
        inputs_bf[t_id].workLength = n_e[0]/args.nb_threads;
        
        if (t_id == args.nb_threads - 1) {
            
            inputs_bf[t_id].workLength += n_e[0] % args.nb_threads;
        }
        pthread_create(&threads[t_id], NULL, &ford_calc_dist_s, &inputs_bf[t_id]);
    }
    for (int i = 0; i < args.nb_threads; i = i + 1) {
        pthread_join(threads[i], NULL);
    }

    int* max_costs = malloc(sizeof(int)*n_e[0]);
    int* max_nodes = malloc(sizeof(int)*n_e[0]);
    struct get_max_inputs inputs_gm[args.nb_threads];
    for (int t_id = 0; t_id < args.nb_threads; t_id = t_id + 1) {
        inputs_gm[t_id].dist = dist;
        inputs_gm[t_id].max_cost = max_costs;
        inputs_gm[t_id].max_node = max_nodes;
        inputs_gm[t_id].nb_nodes = n_e[0];
        inputs_gm[t_id].start = t_id*(n_e[0]/args.nb_threads);
        inputs_gm[t_id].workLength = n_e[0]/args.nb_threads;
        
        if (t_id == args.nb_threads - 1) {
            inputs_gm[t_id].workLength += n_e[0] % args.nb_threads;
        }

        pthread_create(&threads[t_id], NULL, &get_max_mt, &inputs_gm[t_id]);
    }

    for (int i = 0; i < args.nb_threads; i = i + 1) {
        pthread_join(threads[i], NULL);
    }
    struct get_path_inputs inputs_gp[args.nb_threads];

    int32_t** buffer = malloc(sizeof(int32_t*)*n_e[0]);
    if (buffer == NULL) {
        free_matrix(arr, n_e[1]);
        free(n_e);
        free_file_contents(contents);
        free_matrix(dist, n_e[0]);
        free_matrix(path, n_e[0]);
        return 0;
    }
    int32_t* len = malloc(sizeof(int32_t)*n_e[0]);
    if (len == NULL) {
        free_matrix(arr, n_e[1]);
        free(n_e);
        free_file_contents(contents);
        free_matrix(dist, n_e[0]);
        free_matrix(path, n_e[0]);
        free(buffer);
        return 0;
    }
    
    for (int t_id = 0; t_id < args.nb_threads; t_id = t_id + 1) {
        
        inputs_gp[t_id].buffer = buffer;
        inputs_gp[t_id].dest = max_nodes;
        inputs_gp[t_id].len = len;
        inputs_gp[t_id].path = path;
        inputs_gp[t_id].nb_nodes = n_e[0];
        inputs_gp[t_id].start = t_id*(n_e[0]/args.nb_threads);
        inputs_gp[t_id].workLength = n_e[0]/args.nb_threads;
        if (t_id == args.nb_threads - 1) {
            inputs_gp[t_id].workLength += n_e[0] % args.nb_threads;
        }
        
        pthread_create(&threads[t_id], NULL, &get_path_mt, &inputs_gp[t_id]);
    }
    
    for (int t_id = 0; t_id < args.nb_threads; t_id = t_id + 1) {
        pthread_join(threads[t_id], NULL);
    }
    for (int s = 0; s < n_e[0]; s = s + 1) {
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
            uint32_t destination_node = htobe32((uint32_t)max_nodes[s]);
            fwrite(&destination_node,sizeof(uint32_t),1,args.output_stream);

            /*
            Le poids de ce plus court chemin, cs,v. Cette valeur est un entier signé encodé sur 64 bits. S’il
            n’existe pas de plus court chemin depuis s, cette valeur vaut 0.
            */
            int64_t poids_chemin = htobe64((int64_t)max_costs[s]);
            fwrite(&poids_chemin,sizeof(int64_t),1,args.output_stream);

            /*
            Le nombre de nœuds que traverse ce plus court chemin (|Vs,v|), incluant s et v. Cette valeur est
            un entier non-signé encodé sur 32 bits. S’il n’existe pas de plus court chemin depuis s, cette
            valeur vaut 1.
            */
            uint32_t nombre_node_traverse = htobe32((uint32_t)len[s]);
            fwrite(&nombre_node_traverse,sizeof(uint32_t),1,args.output_stream);

            /*
            Chemin 
            */
            for (int i = 0; i < len[s]; i++)
            {
                uint32_t temp = htobe32((uint32_t)buffer[s][i]);
                fwrite(&temp,sizeof(uint32_t),1,args.output_stream);
            }
        }
        // Si pas de fichier de sortie on print les infos
        else{

            printf("Source : %d \n", s);
            printf("Distances : ");
            for (int i = 0; i < n_e[0]; i++)
            {
                printf("%d ", dist[s][i]);
            }
            printf("\n");

            printf("Path : ");
            for (int i = 0; i < n_e[0]; i++)
            {
                printf("%d ",path[s][i]);
            }
            printf("\n");

            printf("Destination : %d\n", max_nodes[s]);
            printf("cout : %d\n",max_costs[s]);
            printf("Nombre de noeuds : %d\n",len[s]);

            printf("chemin : ");
            for (size_t i = 0; i < len[s]; i++)
            {
                printf("%d ",buffer[s][i]);
            }
            printf("\n\n");
        }
        free(buffer[s]);
    }
    free_matrix(dist, n_e[0]);
    free_matrix(path, n_e[0]);
    free_matrix(arr, n_e[1]);
    free(len);
    free(n_e);
    free(buffer);
    free(max_costs);
    free(max_nodes);
    free_file_contents(contents);
    if (args.output_stream != stdout) {
        fclose(args.output_stream);
    }

}