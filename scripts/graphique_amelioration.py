import matplotlib.pyplot as plt
import csv

import matplotlib.pyplot as plt
import csv

mots = []
occurrences = []

with open('mots_top.csv', 'r', encoding='utf-8') as f:
    reader = csv.reader(f)
    next(reader)  # pour sauter l'en tete
    
    for ligne in reader:
        mots.append(ligne[0])
        occurrences.append(int(ligne[1]))

plt.figure(figsize=(12, 6))
plt.bar(mots, occurrences, color='steelblue')
plt.xlabel('Mots', fontsize=12)
plt.ylabel('Nombre d\'occurrences', fontsize=12)
plt.title('Mots les plus fréquents', fontsize=14)
plt.tight_layout()
plt.savefig('mots_frequents.png')
print("Graphique sauvegardé dans mots_frequents.png")
plt.show()
