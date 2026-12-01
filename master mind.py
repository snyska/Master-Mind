#master mind 
import random 

Couleur=("bleu","vert","jaune","orange","rouge","marron","noir","cyan")
Couleur_reference=("B","V","J","O","R","M","N","C")
couleur_simple={"B":"bleu","V":"vert","J":"jaune","O":"orange","R":"rouge","M":"marron","N":"noir","C":"cyan"}


class Master_Mind:
    
    
    def __init__(self):
        self.code_secret=[]
        self.essais_simple=["","","","",""]
        self.essais=["","","","",""]
        self.reponse=[0,0,0,0,0]
        
        
    def __str__(self):
        return f"{self.code_secret} ,{self.essais}"

        
        
    def Code_secret(self):
        for i in range(5):
            self.code_secret.append(random.choice(Couleur))
        
    
    def ajout_essais(self):
        while True :
            print("____________________________________________________")
            n=input(f"Choisi un couleur parmis:\n B : bleu\n V : vert\n J : jaune\n O : orange\n R : rouge\n M : marron\n N : noir\n C : cyan\n 5 fois \n____________________________________________________\n").upper() 
            if n in Couleur_reference:
                break
            else:
                print("Choix invalide")
        self.essais_simple[0]=(n)
        for i in range(4):
            while True :
                n=input().upper()
                if n in Couleur_reference:
                    break
                else :
                    print("Choix invalide")
            self.essais_simple[i+1]=(n)
    
        
            
            
    def affichage_essais(self):
        for i in range(5):
            self.essais[i]=(couleur_simple.get(self.essais_simple[i]))
        return self.essais
    
    
    def detectage(self):
        code_secret_verif=self.code_secret.copy()
        self.reponse=[0,0,0,0,0]
        for i in range(5):
            if code_secret_verif[i]==self.essais[i]:
                self.reponse[i]=2
                code_secret_verif[i]=None
            
        for i in range(5):
                if self.reponse[i]==2:
                    continue
                elif self.essais[i] in code_secret_verif:
                    self.reponse[i]=1
                    code_secret_verif[code_secret_verif.index(self.essais[i])] = None
        return self.reponse
                
                
    
            

def jouer():
    partie = Master_Mind()
    partie.Code_secret()
    for i in range(12):
        partie.ajout_essais()
        print("____________________________________________________")
        print(f"Tentative : {partie.affichage_essais()}")
        print(f"Résultat (2 = Bon, 1 = Mal placé, 0 = Faux) : {partie.detectage()}")
        if partie.detectage()==[2,2,2,2,2]:
            print("____________________________________________________\n")
            print("Vous avez Gagnez !\n")
            print("____________________________________________________")
            break
        
partie=jouer()