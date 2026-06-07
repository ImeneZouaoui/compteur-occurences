import matplotlib.pyplot as plt


fichiers = []
nb_mots_liste = []
temps_liste = []
memoire_liste = []
pic_liste =[]

with open('performances.txt','r') as f :
    for ligne in f :
        parties = ligne.strip().split(',')
        fichiers.append(parties[0])
        nb_mots_liste.append(parties[1])
        temps_liste.append(parties[2])
        memoire_liste.append(parties[3])
        pic_liste.append(parties[4])

print("Données chargées")
print(f"fichiers : {fichiers}") 
print(f"Temps : {temps_liste}")

plt.figure(figsize=(10, 6))

plt.subplot(1, 2, 1)  
plt.plot(nb_mots_liste, temps_liste, 'o-', color='blue')
plt.xlabel('Nombre de mots')
plt.ylabel('Temps (secondes)')
plt.title('Temps d\'exécution')
plt.grid(True)

plt.subplot(1, 2, 2)  
plt.plot(nb_mots_liste, pic_liste, 'o-', color='red')
plt.xlabel('Nombre de mots')
plt.ylabel('Mémoire (octets)')
plt.title('Pic mémoire')
plt.grid(True)

plt.tight_layout()
plt.savefig('performances.png')
plt.show()
        