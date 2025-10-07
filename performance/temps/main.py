# Sources et inspiration de chatGPT
import pandas as pd
import matplotlib.pyplot as plt


def performance():
    # Lecture du fichier CSV à l'aide de Pandas
    df = pd.read_csv('temps_mt_lineaire.csv', index_col='n')

    # Calcul de la moyenne pour chaque ligne
    df_means = df.mean(axis=1)

    # Tracé du graphique à partir des données moyennes
    plt.plot(df_means.index, df_means.values)

    plt.xlabel("Graph_X")
    plt.ylabel('Temps moyen')
    plt.title("Performance code c aléatoire")

    plt.show()


def performance2():
    # Lecture du fichier CSV à l'aide de Pandas
    df = pd.read_csv('perfo2.csv', index_col='n')

    # Calcul de la moyenne pour chaque ligne
    df_means = df.mean(axis=1)

    # Tracé du graphique à partir des données moyennes
    plt.plot(df_means.index, df_means.values)

    plt.xlabel("Graph_X")
    plt.ylabel('Temps moyen')
    plt.title("Performance code c linéaire")

    plt.show()


def performancePython():
    # Lecture du fichier CSV à l'aide de Pandas
    df = pd.read_csv('perfo_py.csv', index_col='n')

    # Calcul de la moyenne pour chaque ligne
    df_means = df.mean(axis=1)

    # Tracé du graphique à partir des données moyennes
    plt.plot(df_means.index, df_means.values)

    plt.xlabel("Graph_X")
    plt.ylabel('Temps moyen')
    plt.title("Performance code Python aléatoire")

    plt.show()


def performancePython2():
    # Lecture du fichier CSV à l'aide de Pandas
    df = pd.read_csv('perfo2_py.csv', index_col='n')

    # Calcul de la moyenne pour chaque ligne
    df_means = df.mean(axis=1)

    # Tracé du graphique à partir des données moyennes
    plt.plot(df_means.index, df_means.values)

    plt.xlabel("Graph_X")
    plt.ylabel('Temps moyen')
    plt.title("Performance code Python linéaire")

    plt.show()


def allC():
    df1 = pd.read_csv('temps_mt_lineaire.csv', index_col=0)
    df2 = pd.read_csv('temps_mono_lineaire.csv', index_col=0)


    # Create a figure and axis object
    fig, ax = plt.subplots(figsize=(10, 6))

    # Plot the data from the first file
    # Calcul de la moyenne pour chaque ligne
    df_means = df1.mean(axis=1)

    # Tracé du graphique à partir des données moyennes
    ax.plot(df_means.index, df_means.values)

    # Plot the data from the second file
    # Calcul de la moyenne pour chaque ligne
    df_means = df2.mean(axis=1)

    # Tracé du graphique à partir des données moyennes
    ax.plot(df_means.index, df_means.values)

    # Set the title and legend
    ax.set_title('Comparison graph aléatoire')
    ax.set_xticks(range(1, 10))
    ax.legend()

    plt.xlabel("Graph_X")
    plt.ylabel('Temps moyen')

    # Display the plot
    plt.show()


def allPython():
    # Read the data from each CSV file into a DataFrame

    df1 = pd.read_csv('temps_m_lineaire.csv', index_col=0)
    df2 = pd.read_csv('temps_mono_lineaire.csv', index_col=0)

    # Create a figure and axis object
    fig, ax = plt.subplots(figsize=(10, 6))

    # Plot the data from the third file
    # Calcul de la moyenne pour chaque ligne
    df_means = df1.mean(axis=1)

    # Tracé du graphique à partir des données moyennes
    ax.plot(df_means.index, df_means.values)

    # Plot the data from the fourth file
    # Calcul de la moyenne pour chaque ligne
    df_means = df2.mean(axis=1)

    # Tracé du graphique à partir des données moyennes
    ax.plot(df_means.index, df_means.values)

    # Set the title and legend
    ax.set_title('Comparison graph linéaire')
    ax.set_xticks(range(1, 5))
    ax.legend()

    plt.xlabel("Graph_X")
    plt.ylabel('Temps moyen')

    # Display the plot
    plt.show()


if __name__ == '__main__':
    allC()
