#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <MLV/MLV_all.h>

typedef struct token{
    int couleur;
    int forme;
    struct token* suivant;
    struct token* suivant_couleur;
    struct token* precedant_couleur;
    struct token* suivant_forme;
    struct token* precedant_forme;
}Tokens,*Liste;

Liste alloue_token(int couleur,int forme){
    Liste manip_locale_token;
    manip_locale_token = (Tokens *)malloc(sizeof(Tokens));
    if (manip_locale_token != NULL){
        manip_locale_token ->couleur = couleur;
        manip_locale_token -> forme = forme;
        manip_locale_token ->suivant = NULL;
        manip_locale_token->suivant_couleur = NULL;
        manip_locale_token->precedant_couleur = NULL;
        manip_locale_token->suivant_forme = NULL;
        manip_locale_token -> precedant_forme = NULL;


    }
    return manip_locale_token;
}

void supprime_token(Tokens *token_cible,Liste *main_chaine){
    Liste tmp = *main_chaine;
    int suppr_debut ;
    while (tmp->suivant != token_cible)
    {
        tmp = tmp->suivant;
    }
    if (token_cible == *main_chaine)
    {
        suppr_debut = 0;
    }
    else
    {
        suppr_debut =-1;
    }

    tmp->suivant = token_cible->suivant;
    tmp = token_cible;
    tmp->precedant_couleur->suivant_couleur = tmp->suivant_couleur;
    tmp->precedant_forme->suivant_forme = tmp->suivant_forme;
    tmp->suivant_couleur->precedant_couleur = tmp->precedant_couleur;
    tmp->suivant_forme->precedant_forme = tmp->precedant_forme;
    if (suppr_debut == 0)
    {
        *main_chaine = tmp->suivant;
    }
    
    token_cible = NULL;
    free(token_cible);
   
 

    
    

    

}



int len_liste(Tokens *lst,char *chaine){
    int cpt =0;
    Tokens *debut = lst;
    
    if (chaine == "Tokens"){
        if (lst != NULL)
        {
            while (1)
            {
                if (lst == debut && cpt >0){
                    return cpt;
                }
                lst = lst->suivant;
                cpt++;
            }
        }
    

    }
    else if (chaine == "Couleurs")
    {
        if (lst != NULL)
        {
            while (1)
            {
                
                if (lst == debut && cpt > 0){
                    
                    return cpt;
                }
                lst = lst->suivant_couleur;
                cpt++;
            }
            printf("LONGUEUR :%d\n",cpt);
            return cpt;
        }
      
    }
    else if (chaine == "Formes")
    {
        if (lst != NULL)
        {
            
            while (1)
            {
                if (lst == debut && cpt >0){
                    return cpt;
                }
                lst = lst->suivant_forme;
                cpt++;
            }
            printf("LONGUEUR :%d\n",cpt);
            return cpt;
        }
    }
    return cpt;
    
    
    
   
  
    
}

void libere_liste(Tokens *main_chaine){
    int cpt;
    int cpt_max = len_liste(main_chaine,"Tokens");
    Tokens *tmp = main_chaine;
    
    if (main_chaine == NULL)
    {
        printf("Liste deja vide !\n");
    }
    else
    {
        while (cpt_max != 0)
        {
            for(cpt = 0;cpt < cpt_max-1;cpt++){
                
                tmp = tmp ->suivant;
                
                
            }
            free(tmp);
            cpt_max = cpt_max -1;
            tmp = main_chaine;
        }
        
        
        
    }
    
    
    
    printf("memoire videe\n");
 
    
    
}

Liste insertion_fin(int forme,int couleur,Liste* main_chaine){
    Liste manip_locale_token;
    Liste tmp = *main_chaine;
    manip_locale_token = alloue_token(couleur,forme);
    if (tmp != NULL){
        while (tmp->suivant != *main_chaine)
        {
   
            tmp = tmp->suivant;
        }
        tmp->suivant = manip_locale_token;
        tmp->suivant->suivant = *main_chaine;

        
    }
   
    return manip_locale_token;
}

Liste insertion_debut(int forme,int couleur,Liste *main_chaine){
    Liste manip_locale_token;
    manip_locale_token = alloue_token(couleur,forme);

    if (manip_locale_token != NULL){
        if (*main_chaine == NULL)
        {
            manip_locale_token ->suivant = *main_chaine;
            *main_chaine = manip_locale_token;
            Liste tmp = *main_chaine;
            while (tmp->suivant != NULL)
            {
                tmp = tmp ->suivant;
            }
            tmp->suivant = *main_chaine;
        }
        else
        {
            
            *main_chaine = insertion_fin(forme,couleur,main_chaine);
        }
        
        
        
        

    }
    return *main_chaine;

}
int elem_in_tab(int tab[],int val,int taille){
    int i;
    for(i = 0;i < taille;i++){
        if (tab[i] == val){
           
            return 0;
        
        }
    }
    return -1;
}



Liste chainage_couleurs(Liste *main_chaine){
    
    int tab_couleurs[4] = {0,1,2,3};
    int i;
    int j;
    int cpt ;


    int couleur_actu;
    Liste tmp = *main_chaine;
    Tokens *debut = *main_chaine;
    for (i= 0;i < 4;i++){
        int couleur_dispo =0;
        cpt = 0;
        couleur_actu = tab_couleurs[i];
        
        while (tmp->couleur != couleur_actu)
        {
            if (cpt == len_liste(*main_chaine,"Tokens")){
                
                couleur_dispo = -1;
                tmp = *main_chaine;
                break;
            }
 
            
            
            tmp = tmp->suivant;
            cpt++;
            
        }
        Liste last_same_couleur_adresse  =tmp ;
        Liste debut_couleur = last_same_couleur_adresse;
       
        tmp = debut;
        if ( couleur_dispo == 0){
            for (j = 0;j<len_liste(*main_chaine,"Tokens");j++){
                if (tmp->couleur == couleur_actu){
                    
                    tmp->precedant_couleur = last_same_couleur_adresse;
                    tmp->precedant_couleur->suivant_couleur = tmp;
                    tmp->suivant_couleur = debut_couleur;
                    last_same_couleur_adresse = tmp;
                }
                tmp = tmp->suivant;
            }
            tmp = debut_couleur;
            tmp->precedant_couleur = last_same_couleur_adresse;
            tmp = last_same_couleur_adresse;
            tmp->suivant_couleur = debut_couleur;
            tmp = *main_chaine;
        }
    }
    return tmp;
}

Liste chainage_formes(Liste *main_chaine){
    int tab_formes[4] = {0,1,2,3};
    int i;
    int j;
    int cpt ;
    

    int forme_actu;
    Liste tmp = *main_chaine;
    Tokens *debut = *main_chaine;
    for (i= 0;i < 4;i++){
        int forme_dispo =0;
        cpt = 0;
        forme_actu = tab_formes[i];
        
        while (tmp->forme != forme_actu)
        {
            if (cpt == len_liste(*main_chaine,"Tokens")){
                
                forme_dispo = -1;
                tmp = *main_chaine;
                break;
            }
 
            
            
            tmp = tmp->suivant;
            cpt++;
            
        }
        Liste last_same_forme_adresse  =tmp ;
        Liste debut_forme = last_same_forme_adresse;
       
        tmp = debut;
        if ( forme_dispo == 0){
            for (j = 0;j<len_liste(*main_chaine,"Tokens");j++){
                if (tmp->forme == forme_actu){
                    
                    tmp->precedant_forme = last_same_forme_adresse;
                    tmp->precedant_forme->suivant_forme = tmp;
                    tmp->suivant_forme = debut_forme;
                    last_same_forme_adresse = tmp;
                }
                tmp = tmp->suivant;
            }
            tmp = debut_forme;
            tmp->precedant_forme = last_same_forme_adresse;
            tmp = last_same_forme_adresse;
            tmp->suivant_forme = debut_forme;
            tmp = *main_chaine;
        }
    }
    return tmp;

}



void affiche_liste(Tokens *main_chaine){
    
    Tokens *debut = main_chaine;
    Tokens *tmp = main_chaine;
    int cpt= 0;
    if (main_chaine == NULL)
    {
        printf("carré\n");
    }
    printf("DEBUT LISTE :\n");
    while(1){
        if (tmp == debut && cpt >0)
        {

            break;
        }
        
        printf("(Forme:%d,Couleur:%d)->",tmp->forme,tmp->couleur);
        tmp = tmp -> suivant;
        cpt++;
        
        

    }
    printf("FIN LISTE \n");
}
void affiche_listes_couleurs(Tokens *main_chaine){
    int i;
    int tab[4] ={10,10,10,10} ;
    int cpt_iter = 0;
    int cpt = 0;
    int j;
    Tokens *tmp = main_chaine;
    do
    {
        if (elem_in_tab(tab,tmp->couleur,4)==-1)
        {
           
            tab[cpt_iter] = tmp->couleur;
            cpt_iter++;
        }
        
        tmp = tmp->suivant;
    } while (tmp != main_chaine);
    for(i =0;i<cpt_iter;i++){
        printf("couleur:%d\n",tab[i]);
    }
    for(j=0;j<cpt_iter;j++){
        while (tmp->couleur != tab[j])
        {
            tmp = tmp->suivant;
        }
        
        while (cpt != len_liste(tmp,"Couleurs"))
        {
            printf("(Forme:%d,Couleur:%d)->",tmp->forme,tmp->couleur);
            tmp =tmp->suivant_couleur;
            cpt++;
        }
        printf("\n");
        tmp = main_chaine;
        cpt =0;
    }
}

void affiche_listes_formes(Tokens *main_chaine){
    int i;
    int tab[4] ={10,10,10,10} ;
    int cpt_iter = 0;
    int cpt = 0;
    int j;
    Tokens *tmp = main_chaine;
    do
    {
        if (elem_in_tab(tab,tmp->forme,4)==-1)
        {
           
            tab[cpt_iter] = tmp->forme;
            cpt_iter++;
        }
        
        tmp = tmp->suivant;
    } while (tmp != main_chaine);
    for(i =0;i<cpt_iter;i++){
        printf("forme:%d\n",tab[i]);
    }
    for(j=0;j<cpt_iter;j++){
        while (tmp->forme != tab[j])
        {
            tmp = tmp->suivant;
        }
        
        while (cpt != len_liste(tmp,"Formes"))
        {
            printf("(Forme:%d,Couleur:%d)->",tmp->forme,tmp->couleur);
            tmp =tmp->suivant_forme;
            cpt++;
        }
        printf("\n");
        tmp = main_chaine;
        cpt =0;
    }
}




void decalage_circulaire_formes(Tokens *token_selected,Liste *main_chaine){

    Liste tmp = token_selected;
    Liste tmp_iter = *main_chaine;
    int cpt_decalage =0;
    
    while (tmp_iter != tmp)
    {
        tmp_iter = tmp_iter ->suivant;
    }
    
    int actu_forme=tmp_iter->forme;
    
    int saved_forme;
   
    while (cpt_decalage != len_liste(*main_chaine,"Couleurs")+1)
    {

        
       
        tmp_iter = tmp_iter->precedant_couleur;
        saved_forme = tmp_iter->forme;
        tmp_iter->forme =actu_forme;
        actu_forme = saved_forme;
    

        cpt_decalage++;

    }
    printf("LONGUEUR :%d\n",cpt_decalage);
}


void decalage_circulaire_couleurs(Tokens *token_selected,Liste *main_chaine){

    Liste tmp = token_selected;
    Liste tmp_iter = *main_chaine;
    int cpt_decalage =0;
   
    while (tmp_iter != tmp)
    {
        tmp_iter = tmp_iter ->suivant;
    }
 
    int actu_couleur=tmp_iter->couleur;
    
    int saved_couleur;
  
    while (cpt_decalage != len_liste(*main_chaine,"Formes")+1)
    {

        
       
        tmp_iter = tmp_iter->precedant_forme;
        saved_couleur = tmp_iter->couleur;
        tmp_iter->couleur =actu_couleur;
        actu_couleur = saved_couleur;
    
        

        cpt_decalage++;

    }
    printf("LONGUEUR :%d\n",cpt_decalage);
}
int deletion_tokens(Liste *main_chaine){

    int cpt_iter =0;
    Liste tmp =*main_chaine;

    chainage_couleurs(main_chaine);
    chainage_formes(main_chaine);
    while (cpt_iter != len_liste(*main_chaine,"Tokens"))
    {
        if (len_liste(*main_chaine,"Tokens")>2)
        {
            if (tmp->couleur == tmp->suivant->couleur && tmp->suivant->couleur == tmp->suivant->suivant->couleur)
            {
                printf("\nSUPPRESSION COULEUR !\n");
        
                
                supprime_token(tmp,main_chaine);
                supprime_token(tmp->suivant,main_chaine);
                supprime_token(tmp->suivant->suivant,main_chaine);
                
                
            
                return 1;
                
                
                
 
            }
            if (tmp->forme == tmp->suivant->forme && tmp->suivant->forme == tmp->suivant->suivant->forme)
            {
                printf("\nSUPPRESSION FORME !\n");
              
               
                supprime_token(tmp,main_chaine);
                supprime_token(tmp->suivant,main_chaine);
                supprime_token(tmp->suivant->suivant,main_chaine);
   
        
                return 1;
                
                
               
            }
            tmp = tmp->suivant;
            cpt_iter++;
            
        }
        else
        {
            break;
        }
        
    }
    return 0;
    
    
 
}

void sauvegarde_score(int score,char pseudo_joueur[]){
    FILE *fichier = fopen("score.txt", "r+w");
    if(fichier == NULL){

        FILE *fichier = fopen("score.txt", "w");

        int seconds, minutes, hours, day, month, year, day_of_the_week;
        MLV_get_date(&seconds, &minutes, &hours, &day, &month, &year, &day_of_the_week);

        if(minutes >=10){
            fprintf(fichier, "%s, Score : %d, le %d/%d/%d à %d:%d\n",pseudo_joueur,score, day, month+1, year, hours, minutes);
        }
        else{
            fprintf(fichier, "%s, Score : %d, le %d/%d/%d à %d:0%d\n",pseudo_joueur,score, day, month+1, year, hours, minutes);
        }

        fclose(fichier);

    }
    
    else{
        int seconds, minutes, hours, day, month, year, day_of_the_week;
        MLV_get_date(&seconds, &minutes, &hours, &day, &month, &year, &day_of_the_week);

        fseek(fichier, 0 , SEEK_END);
        if(minutes >=10){
            fprintf(fichier, "%s, Score : %d, le %d/%d/%d à %d:%d\n",pseudo_joueur,score, day, month+1, year, hours, minutes);
        }
        else{
            fprintf(fichier, "%s, Score : %d, le %d/%d/%d à %d:0%d\n",pseudo_joueur,score, day, month+1, year, hours, minutes);
        }
        fclose(fichier);
    }
}

void rectangle(int couleur, int *espace_suivant, int *espace_selection, int hauteur, int *compteur_selection){
/*Va dessiner un carrée selon la couleur et la hauteur*/
	if(hauteur == 800){

		switch(couleur){
			case 0 : MLV_draw_filled_rectangle(200+ *espace_selection, hauteur, 50, 50, MLV_COLOR_RED);break;
			case 1 : MLV_draw_filled_rectangle(200+ *espace_selection, hauteur, 50, 50, MLV_COLOR_GREEN);break;
			case 2 : MLV_draw_filled_rectangle(200+ *espace_selection, hauteur, 50, 50, MLV_COLOR_BLUE);break;
			case 3 : MLV_draw_filled_rectangle(200+ *espace_selection, hauteur, 50, 50, MLV_COLOR_YELLOW);break;
		}
		MLV_draw_rectangle(200 + *espace_selection, hauteur, 50, 50, MLV_COLOR_BLACK);
		*espace_selection += 50 +20;
		*compteur_selection +=1;
	}

	else{
		switch(couleur){
			case 0 : MLV_draw_filled_rectangle(200+ *espace_suivant, hauteur, 50, 50, MLV_COLOR_RED); break;
			case 1 : MLV_draw_filled_rectangle(200+ *espace_suivant, hauteur, 50, 50, MLV_COLOR_GREEN); break;
			case 2 : MLV_draw_filled_rectangle(200+ *espace_suivant, hauteur, 50, 50, MLV_COLOR_BLUE); break;
			case 3 : MLV_draw_filled_rectangle(200+ *espace_suivant, hauteur, 50, 50, MLV_COLOR_YELLOW); break;
		}
		MLV_draw_rectangle(200 + *espace_suivant, hauteur, 50, 50, MLV_COLOR_BLACK);
		*espace_suivant += 50 +20;
	}
	MLV_actualise_window();
}

void cercle(int couleur, int *espace_suivant, int *espace_selection, int hauteur, int *compteur_selection){
	if(hauteur == 800){
		switch(couleur){
			case 0 : MLV_draw_filled_circle( 225+ *espace_selection, hauteur + 25, 25, MLV_COLOR_RED ); break;
			case 1 : MLV_draw_filled_circle( 225+ *espace_selection, hauteur + 25, 25, MLV_COLOR_GREEN ); break;
			case 2 : MLV_draw_filled_circle( 225+ *espace_selection, hauteur + 25, 25, MLV_COLOR_BLUE); break;
			case 3 : MLV_draw_filled_circle( 225+ *espace_selection, hauteur + 25, 25, MLV_COLOR_YELLOW ); break;
		}
		MLV_draw_circle(225+ *espace_selection, hauteur + 25, 25, MLV_COLOR_BLACK);
		*espace_selection += 50 +20;
		*compteur_selection +=1;
	}
	else{
		switch(couleur){
			case 0 : MLV_draw_filled_circle( 225+ *espace_suivant, hauteur + 25, 25, MLV_COLOR_RED ); break;
			case 1 : MLV_draw_filled_circle( 225+ *espace_suivant, hauteur + 25, 25, MLV_COLOR_GREEN ); break;
			case 2 : MLV_draw_filled_circle( 225+ *espace_suivant, hauteur + 25, 25, MLV_COLOR_BLUE ); break;
			case 3 : MLV_draw_filled_circle( 225+ *espace_suivant, hauteur + 25, 25, MLV_COLOR_YELLOW ); break;
		}
		MLV_draw_circle(225+ *espace_suivant, hauteur + 25, 25, MLV_COLOR_BLACK);
		*espace_suivant += 50 +20;
	}
	MLV_actualise_window();
}

void triangle(int couleur, int *espace_suivant, int *espace_selection, int hauteur, int *compteur_selection){
	if(hauteur == 800){
		int coordonnee1_x[3] = {200 + *espace_selection, 250 + *espace_selection, 225 + *espace_selection};
		int coordonnee1_y[3] = {hauteur + 50, hauteur + 50, hauteur};

		switch(couleur){
			case 0 : MLV_draw_filled_polygon( coordonnee1_x, coordonnee1_y, 3, MLV_COLOR_RED ); break;
			case 1 : MLV_draw_filled_polygon( coordonnee1_x, coordonnee1_y, 3, MLV_COLOR_GREEN); break;
			case 2 : MLV_draw_filled_polygon( coordonnee1_x, coordonnee1_y, 3, MLV_COLOR_BLUE); break;
			case 3: MLV_draw_filled_polygon( coordonnee1_x, coordonnee1_y, 3, MLV_COLOR_YELLOW); break;
		}
		MLV_draw_polygon(coordonnee1_x, coordonnee1_y, 3, MLV_COLOR_BLACK);
		*espace_selection += 50 +20;
		*compteur_selection +=1;
	}
	else{
		int coordonnee1_x[3] = {200 + *espace_suivant, 250 + *espace_suivant, 225 + *espace_suivant};
		int coordonnee1_y[3] = {hauteur + 50, hauteur + 50, hauteur};

		switch(couleur){
			case 0 : MLV_draw_filled_polygon( coordonnee1_x, coordonnee1_y, 3, MLV_COLOR_RED ); break;
			case 1 : MLV_draw_filled_polygon( coordonnee1_x, coordonnee1_y, 3, MLV_COLOR_GREEN); break;
			case 2 : MLV_draw_filled_polygon( coordonnee1_x, coordonnee1_y, 3, MLV_COLOR_BLUE); break;
			case 3 : MLV_draw_filled_polygon( coordonnee1_x, coordonnee1_y, 3, MLV_COLOR_YELLOW); break;
		}
		MLV_draw_polygon(coordonnee1_x, coordonnee1_y, 3, MLV_COLOR_BLACK);
		*espace_suivant += 50 +20;
	}

	MLV_actualise_window();
}

void diamant(int couleur, int *espace_suivant, int *espace_selection, int hauteur, int *compteur_selection){
	if(hauteur == 800){
		int coordonnee1_x[4] = {200 + *espace_selection, 225 + *espace_selection, 250 + *espace_selection, 225 + *espace_selection};
		int coordonnee1_y[4] = {hauteur + 25, hauteur + 50, hauteur + 25, hauteur};
		switch(couleur){
			case 0: MLV_draw_filled_polygon( coordonnee1_x, coordonnee1_y, 4, MLV_COLOR_RED); break;
			case 1 : MLV_draw_filled_polygon( coordonnee1_x, coordonnee1_y, 4, MLV_COLOR_GREEN); break;
			case 2 : MLV_draw_filled_polygon( coordonnee1_x, coordonnee1_y, 4, MLV_COLOR_BLUE); break;
			case 3 : MLV_draw_filled_polygon( coordonnee1_x, coordonnee1_y, 4, MLV_COLOR_YELLOW); break;
		}
		MLV_draw_polygon( coordonnee1_x, coordonnee1_y, 4, MLV_COLOR_BLACK);
		*espace_selection += 50 +20;
		*compteur_selection +=1;
	}
	else{
		int coordonnee1_x[4] = {200 + *espace_suivant, 225 + *espace_suivant, 250 + *espace_suivant, 225 + *espace_suivant};
		int coordonnee1_y[4] = {hauteur + 25, hauteur + 50, hauteur + 25, hauteur};
		switch(couleur){
			case 0 : MLV_draw_filled_polygon( coordonnee1_x, coordonnee1_y, 4, MLV_COLOR_RED); break;
			case 1 : MLV_draw_filled_polygon( coordonnee1_x, coordonnee1_y, 4, MLV_COLOR_GREEN); break;
			case 2 : MLV_draw_filled_polygon( coordonnee1_x, coordonnee1_y, 4, MLV_COLOR_BLUE); break;
			case 3 : MLV_draw_filled_polygon( coordonnee1_x, coordonnee1_y, 4, MLV_COLOR_YELLOW); break;
		}
		MLV_draw_polygon( coordonnee1_x, coordonnee1_y, 4, MLV_COLOR_BLACK);
		*espace_suivant += 50 +20;
	}

	MLV_actualise_window();
}

void draw_token(Tokens *token,int *espace_suivant, int *espace_selection, int hauteur, int *compteur_selection){
    switch (token->forme)
    {
    case 0: cercle(token->couleur,espace_suivant,espace_selection,hauteur,compteur_selection) ;break;
    
    case 1: rectangle(token->couleur,espace_suivant,espace_selection,hauteur,compteur_selection);break;
    
    case 2: triangle(token->couleur,espace_suivant,espace_selection,hauteur,compteur_selection);break;
    
    case 3:diamant(token->couleur,espace_suivant,espace_selection,hauteur,compteur_selection) ;break;
    }


}

void draw_token_preview(int forme,int couleur,int *espace_suivant_preview,int *espace_selection_preview,int hauteur,int *compteur_selection){
    switch (forme)
    {
    case 0: cercle(couleur,espace_suivant_preview,espace_selection_preview,hauteur,compteur_selection) ;break;
    
    case 1: rectangle(couleur,espace_suivant_preview,espace_selection_preview,hauteur,compteur_selection);break;
    
    case 2: triangle(couleur,espace_suivant_preview,espace_selection_preview,hauteur,compteur_selection);break;
    
    case 3:diamant(couleur,espace_suivant_preview,espace_selection_preview,hauteur,compteur_selection) ;break;
    }

}

void graph_tokens_preview(int tab_formes_preview[],int tab_couleurs_preview[],int *forme,int *couleur){
    int i;
    
    *forme = tab_formes_preview[4];
    *couleur = tab_couleurs_preview[4];
 
    for( i= 4;i>0;i--){
        tab_formes_preview[i] = tab_formes_preview[i-1];
        tab_couleurs_preview[i] = tab_couleurs_preview[i-1];
      

    }
    tab_formes_preview[0] = MLV_get_random_integer(0,4);
    tab_couleurs_preview[0] =MLV_get_random_integer(0,4);
}   

void affiche_score(int score){
    MLV_Font* phrase = MLV_load_font( "Deqboza.ttf" , 20 );

    char score_char[3];
    char mot_score[8] ="Score :";


    sprintf(score_char,"%d",score);
    strncat(mot_score,score_char,3);
    const char* affiche = mot_score;
    MLV_draw_text_with_font(800, 50, affiche, phrase, MLV_COLOR_WHITE);
    MLV_actualise_window();
    
    MLV_free_font(phrase);
}

void graph_all_tokens(Liste *main_chaine,int *espace_suivant, int *espace_selection, int hauteur, int *compteur_selection,int tab_formes_preview[],int tab_couleurs_preview[]){
    Tokens *tmp = *main_chaine;
    int cpt =0;
    int espace_suivant_preview = 0;
    int espace_selection_preview =0;
    int hauteur_preview = 150;
    int compteur_selection_preview =0;
    int i;
    MLV_draw_filled_rectangle( 0, 0, 1000, 1000, MLV_COLOR_SKYBLUE4 );
    MLV_draw_filled_rectangle( 0, 775, 1000, 100, MLV_COLOR_GREY43 );
    MLV_draw_rectangle( 0, 775, 1000, 100, MLV_COLOR_BLACK);

    int coordonnee4_x[7] = {450, 330, 305, 300, 395, 375, 495};
    int coordonnee4_y[7] = {240, 365, 335, 440, 445, 415, 300};

    int coordonnee5_x[7] = {560, 680, 705, 710, 615, 635, 515};

    MLV_draw_filled_polygon(coordonnee4_x, coordonnee4_y, 7, MLV_COLOR_GREY43);
    MLV_draw_polygon(coordonnee4_x, coordonnee4_y, 7, MLV_COLOR_BLACK);

    MLV_draw_filled_polygon(coordonnee5_x, coordonnee4_y, 7, MLV_COLOR_GREY43);
    MLV_draw_polygon(coordonnee5_x, coordonnee4_y, 7, MLV_COLOR_BLACK);

	MLV_draw_filled_rectangle( 160, 125, 400, 100, MLV_COLOR_GREY43 );
    MLV_draw_rectangle( 160, 125, 400, 100, MLV_COLOR_BLACK);


    for (i = 0;i < 5;i++){
        draw_token_preview(tab_formes_preview[i],tab_couleurs_preview[i],&espace_suivant_preview,&espace_selection_preview,hauteur_preview,&compteur_selection_preview);

    }

    while (cpt != len_liste(*main_chaine,"Tokens"))
    {
        draw_token(tmp,espace_suivant,espace_selection,hauteur,compteur_selection);
        tmp = tmp->suivant;
        cpt++;
    }
    MLV_actualise_window();
    
}
int token_to_position(Tokens *token_cible,Liste *main_chaine){
    int pos =0;
    Liste tmp =*main_chaine;
    while (tmp != token_cible)
    {
        tmp=tmp->suivant;
        pos++;
    }
    return pos;
    
}

Liste position_to_token(int pos,Liste *main_chaine){
    Liste tmp = *main_chaine;
    int cpt_iter = 0;
    while (cpt_iter != pos)
    {
        tmp = tmp->suivant;
        cpt_iter++;
    }
    return tmp;
    

}
int clic_to_position(int x ,int y,Liste *main_chaine){
    int cpt_iter =0;
    x = x -200;
    if (y>= 800 && y<= 850){
        while (x > 70)
        {
            
            x = x -70;
            cpt_iter++;
        }
        if (x > 50 || cpt_iter > len_liste(*main_chaine,"Tokens")){
            return -1;
        }
        
    }
    else
    {
        return -1;
    }
    
    return cpt_iter;
}

void bouton_decalage_formes(Tokens *token_cible,int position){
    int x_button =200+(position*70);
    int y_button = 740;

    switch(token_cible->couleur){
			case 0 : MLV_draw_filled_rectangle(x_button,y_button, 50, 50, MLV_COLOR_RED); break;
			case 1 : MLV_draw_filled_rectangle(x_button,y_button, 50, 50, MLV_COLOR_GREEN); break;
			case 2 : MLV_draw_filled_rectangle(x_button,y_button, 50, 50, MLV_COLOR_BLUE); break;
			case 3 : MLV_draw_filled_rectangle(x_button,y_button, 50, 50, MLV_COLOR_YELLOW); break;
		}
    MLV_actualise_window();

}

void bouton_decalage_couleurs(Tokens *token_cible,int position){
    int x_button =200+(position*70);
    int y_button = 870;
    int coordonnee_triangle_x[3] = {x_button, 50 + x_button,25 + x_button};
	int coordonnee_triangle_y[3] = {y_button + 50, y_button + 50, y_button};
    int coordonnee_diamant_x[4] = {x_button, 25 +x_button, 50 +x_button, 25 + x_button};
	int coordonnee_diamant_y[4] = {y_button + 25, y_button + 50, y_button+ 25, y_button};
    switch(token_cible->forme){
        case 0 : MLV_draw_circle(x_button+25,y_button+25,25,MLV_COLOR_BLACK); break;
        case 1 : MLV_draw_rectangle(x_button,y_button, 50, 50, MLV_COLOR_BLACK); break;
        case 2 : MLV_draw_polygon(coordonnee_triangle_x,coordonnee_triangle_y,3,MLV_COLOR_BLACK); break;
        case 3 : MLV_draw_polygon(coordonnee_diamant_x,coordonnee_diamant_y,4, MLV_COLOR_BLACK); break;
	}
    MLV_actualise_window();


}

int  boutons_decalages_onclick(int position){
    int x_click,y_click;
    MLV_wait_mouse(&x_click,&y_click);

    if( x_click >= 200+(position*70) && x_click <= 200+(position*70)+50 && y_click >= 740 && y_click <= 790){
        printf("DECALAGE FORME (%d,%d)\n",x_click,y_click);
        return 0;
    }
    if (x_click >= 200+(position*70) && x_click <= 200+(position*70)+50 && y_click >= 870 && y_click <= 920)
    {
        printf("DECALAGE COULEURS(%d,%d)\n",x_click,y_click);
        return 1;
    }
    else
    {
        return -1;
    }
    
    
    
    

}


void insertion_debut_button(){
	MLV_draw_filled_rectangle(50, 500, 200, 50, MLV_COLOR_STEELBLUE);
	MLV_draw_rectangle(50, 500, 200, 50, MLV_COLOR_BLACK);
	MLV_draw_text(80,515, "INSERTION DEBUT", MLV_COLOR_BLACK);
	MLV_actualise_window();
}

void insertion_fin_button(){
	MLV_draw_filled_rectangle(750, 500,200, 50, MLV_COLOR_STEELBLUE);
	MLV_draw_rectangle(750, 500,200, 50, MLV_COLOR_BLACK);
	MLV_draw_text(790,515, "INSERTION FIN", MLV_COLOR_BLACK);
	MLV_actualise_window();
}

void update_window(Liste *main_chaine,int *espace_suivant, int *espace_selection, int hauteur, int *compteur_selection,int tab_formes_preview[],int tab_couleurs_preview[],int score){
    *espace_selection = 0;
    insertion_fin_button();
    insertion_debut_button();
    affiche_score(score);
    graph_all_tokens(main_chaine,espace_suivant,espace_selection,hauteur,compteur_selection,tab_formes_preview,tab_couleurs_preview);
    MLV_actualise_window();
    
    
    
}


int insertion_debut_onclick(int x_click,int y_click){
    if (x_click >= 50 && x_click <= 250 && y_click >= 500 && y_click <= 550){
        return 0;
    }
    else
    {
        return -1;
    }
    

}
int insertion_fin_onclick(int x_click,int y_click){
    
    if (x_click >= 750 && x_click <= 950 && y_click >= 500 && y_click <= 550){
        return 0;
    }
    else
    {
        return -1;
    }

}

void affiche_score_fin(int *score){
    char score_char[10];
    int x, y, i;

    MLV_Font* Gros_titre = MLV_load_font( "BabySchoolItalic.ttf" , 50 );
    MLV_Font* titre = MLV_load_font( "BabySchoolItalic.ttf" , 40 );
    MLV_Font* Gros_score = MLV_load_font( "BabySchoolItalic.ttf" , 70 );

    sprintf(score_char, "%d", *score);

    MLV_draw_filled_rectangle( 0, 0, 1000, 1000, MLV_COLOR_SKYBLUE4);


    MLV_draw_text_with_font(325, 50, "Fin de la partie !", Gros_titre, MLV_COLOR_WHITE);
    for(i=0; i<5; i++){
        MLV_draw_line(320, 100+i, 690, 100+i, MLV_COLOR_WHITE);
    }

    MLV_draw_text_with_font(175, 400, "Bravo, vous avez obtenu un score de :", titre, MLV_COLOR_WHITE);
    MLV_draw_text_with_font(425, 600, score_char, Gros_score, MLV_COLOR_WHITE);

    MLV_actualise_window();
    MLV_wait_mouse(&x, &y);

    MLV_free_font( Gros_titre );
    MLV_free_font( titre );
    MLV_free_font( Gros_score );

}






void affiche_menu(){
    int width = 1000;
	int height = 1000;
	int i, j;

	MLV_Font* font = MLV_load_font( "BabySchoolItalic.ttf" , 50 );


	

	MLV_draw_filled_rectangle( 0, 0, width, height, MLV_COLOR_SKYBLUE4);

	/*
	//
	// Charge une font en mémoire
	//
	*/


	for(i = 0; i<3; i++){
		MLV_draw_filled_rectangle(300, 200 + 150*i, 400, 100, MLV_COLOR_GREY);
		for(j = 0; j<3; j++){
			MLV_draw_rectangle(300+j, 200 + 150*i+j, 400, 100, MLV_COLOR_BLACK);
		}
	}

	/*
	//
	// Affiche un texte avec la font qui vient d'être chargée
	//
	*/

	MLV_draw_text_with_font(365, 50, "THREETOGO !", font, MLV_COLOR_WHITE);

	for(i=0; i<5; i++){
		MLV_draw_line(360, 100+i, 660, 100+i, MLV_COLOR_WHITE);
	}
	

	MLV_draw_text_with_font(425, 225, "JOUER", font, MLV_COLOR_WHITE);
	MLV_draw_text_with_font(375, 375, "HISTORIQUE", font, MLV_COLOR_WHITE);
	MLV_draw_text_with_font(400, 525, "QUITTER", font, MLV_COLOR_WHITE);

	MLV_draw_filled_rectangle(0, 850, 200, 150, MLV_COLOR_GREY);
	MLV_draw_filled_rectangle(800, 850, 200, 150, MLV_COLOR_GREY);

	for(j = 0; j<3; j++){
		MLV_draw_rectangle(-1-j, 850-j, 201, 155, MLV_COLOR_BLACK);
	}

	for(j = 0; j<3; j++){
		MLV_draw_rectangle(800+j, 850-j, 201, 155, MLV_COLOR_BLACK);
	}

	MLV_draw_text_with_font(15, 900, "Options", font, MLV_COLOR_WHITE);
	MLV_draw_text_with_font(825, 900, "Règles", font, MLV_COLOR_WHITE);


	MLV_actualise_window();

    free(font);

}

void regles(){

	
	int i, x, y,instruction = 1;

	MLV_Font* Gros_titre = MLV_load_font( "BabySchoolItalic.ttf" , 50 );
	MLV_Font* titre = MLV_load_font( "BabySchoolItalic.ttf" , 40 );
	MLV_Font* phrase = MLV_load_font( "Deqboza.ttf" , 30 );


	MLV_draw_filled_rectangle( 0, 0, 1000, 1000, MLV_COLOR_SKYBLUE4);


	/*TITRE DE LA PAGE*/

	MLV_draw_text_with_font(420, 50, "Règles :", Gros_titre, MLV_COLOR_WHITE);

	for(i=0; i<5; i++){
		MLV_draw_line(410, 100+i, 600, 100+i, MLV_COLOR_WHITE);
	}

	/*BUT DU JEU*/

	MLV_draw_text_with_font(20, 150, "- But du jeu :", titre, MLV_COLOR_WHITE);

	MLV_draw_text_with_font(25, 210, "C'est très simple, il faut avoir le plus de point possible avant la fin du temps! (2 mins)", phrase, MLV_COLOR_WHITE);

	/*COMMANDES*/

	MLV_draw_text_with_font(20, 275, "- Comment faire ?", titre, MLV_COLOR_WHITE);

	MLV_draw_text_with_font(25, 335, "Pour gagner des points, il va falloir que dans la ligne du bas, il y ait 3 tokens de la ", phrase, MLV_COLOR_WHITE);
	MLV_draw_text_with_font(25, 365, "même forme ou de la même couleur.", phrase, MLV_COLOR_WHITE);

	MLV_draw_text_with_font(25, 410, "Exemples :", phrase, MLV_COLOR_WHITE);

	MLV_draw_filled_rectangle(200, 405, 50, 50, MLV_COLOR_RED);
	MLV_draw_filled_rectangle(260, 405, 50, 50, MLV_COLOR_BLUE);
	MLV_draw_filled_rectangle(320, 405, 50, 50, MLV_COLOR_GREEN);
	MLV_draw_rectangle(200, 405, 50, 50, MLV_COLOR_BLACK);
	MLV_draw_rectangle(260, 405, 50, 50, MLV_COLOR_BLACK);
	MLV_draw_rectangle(320, 405, 50, 50, MLV_COLOR_BLACK);

	MLV_draw_text_with_font(400, 410, "OU", phrase, MLV_COLOR_WHITE);

	MLV_draw_filled_circle( 500, 430, 25, MLV_COLOR_YELLOW );
	MLV_draw_filled_rectangle(535, 405, 50, 50, MLV_COLOR_YELLOW);
	int coordonnee1_x[3] = {600, 650, 625};
	int coordonnee1_y[3] = {455, 455, 405};
	MLV_draw_filled_polygon( coordonnee1_x, coordonnee1_y, 3, MLV_COLOR_YELLOW );
	MLV_draw_circle( 500, 430, 25, MLV_COLOR_BLACK );
	MLV_draw_rectangle(535, 405, 50, 50, MLV_COLOR_BLACK);
	MLV_draw_polygon( coordonnee1_x, coordonnee1_y, 3, MLV_COLOR_BLACK );

	/*FONCTION*/

	MLV_draw_text_with_font(20, 475, "- Les fonctions :", titre, MLV_COLOR_WHITE);

	MLV_draw_text_with_font(25, 535, "Vous pouvez ajouter les tokens de la ligne du haut à la ligne du bas en appuyant sur les", phrase, MLV_COLOR_WHITE);
	MLV_draw_text_with_font(25, 565, "flèches, la flèche de gauche pour mettre le token à gauche de tous les autres et la", phrase, MLV_COLOR_WHITE);
	MLV_draw_text_with_font(25, 595, "flèche de droite pour le mettre à droite de tous les autres.", phrase, MLV_COLOR_WHITE);

	MLV_draw_text_with_font(25, 645, "Il est aussi possible de changer la couleur des tokens de même forme en les décalant par la", phrase, MLV_COLOR_WHITE);
	MLV_draw_text_with_font(25, 675, "gauche.", phrase, MLV_COLOR_WHITE);

	MLV_draw_text_with_font(25, 720, "Exemples :", phrase, MLV_COLOR_WHITE);

	MLV_draw_filled_rectangle(200, 715, 50, 50, MLV_COLOR_RED);
	MLV_draw_filled_circle( 285, 740, 25, MLV_COLOR_YELLOW );
	MLV_draw_filled_rectangle(320, 715, 50, 50, MLV_COLOR_BLUE);
	MLV_draw_filled_rectangle(380, 715, 50, 50, MLV_COLOR_GREEN);
	MLV_draw_rectangle(200, 715, 50, 50, MLV_COLOR_BLACK);
	MLV_draw_circle( 285, 740, 25, MLV_COLOR_BLACK );
	MLV_draw_rectangle(320, 715, 50, 50, MLV_COLOR_BLACK);
	MLV_draw_rectangle(380, 715, 50, 50, MLV_COLOR_BLACK);

	MLV_draw_text_with_font(450, 720, "devient :", phrase, MLV_COLOR_WHITE);

	MLV_draw_filled_rectangle(550, 715, 50, 50, MLV_COLOR_BLUE);
	MLV_draw_filled_circle( 635, 740, 25, MLV_COLOR_YELLOW );
	MLV_draw_filled_rectangle(670, 715, 50, 50, MLV_COLOR_GREEN);
	MLV_draw_filled_rectangle(730, 715, 50, 50, MLV_COLOR_RED);
	MLV_draw_rectangle(550, 715, 50, 50, MLV_COLOR_BLACK);
	MLV_draw_circle( 635, 740, 25, MLV_COLOR_BLACK );
	MLV_draw_rectangle(670, 715, 50, 50, MLV_COLOR_BLACK);
	MLV_draw_rectangle(730, 715, 50, 50, MLV_COLOR_BLACK);

	MLV_draw_text_with_font(25, 780, "De même, il est aussi possible de changer la forme des tokens de même couleur en les", phrase, MLV_COLOR_WHITE);
	MLV_draw_text_with_font(25, 810, "décalant par la gauche.", phrase, MLV_COLOR_WHITE);

	MLV_draw_text_with_font(25, 855, "Exemples :", phrase, MLV_COLOR_WHITE);

	MLV_draw_filled_circle( 200, 880, 25, MLV_COLOR_YELLOW );
	MLV_draw_filled_rectangle(235, 855, 50, 50, MLV_COLOR_YELLOW);
	MLV_draw_filled_rectangle(295, 855, 50, 50, MLV_COLOR_RED);
	int coordonnee2_x[3] = {355, 405, 380};
	int coordonnee2_y[3] = {905, 905, 855};
	MLV_draw_filled_polygon( coordonnee2_x, coordonnee2_y, 3, MLV_COLOR_YELLOW );

	MLV_draw_circle( 200, 880, 25, MLV_COLOR_BLACK );
	MLV_draw_rectangle(235, 855, 50, 50, MLV_COLOR_BLACK);
	MLV_draw_rectangle(295, 855, 50, 50, MLV_COLOR_BLACK);
	MLV_draw_polygon( coordonnee2_x, coordonnee2_y, 3, MLV_COLOR_BLACK );

	MLV_draw_text_with_font(450, 855, "devient :", phrase, MLV_COLOR_WHITE);

	MLV_draw_filled_rectangle(550, 855, 50, 50, MLV_COLOR_YELLOW);
	int coordonnee3_x[3] = {610, 660, 635};
	int coordonnee3_y[3] = {905, 905, 855};
	MLV_draw_filled_polygon( coordonnee3_x, coordonnee3_y, 3, MLV_COLOR_YELLOW );
	MLV_draw_filled_rectangle(670, 855, 50, 50, MLV_COLOR_RED);
	MLV_draw_filled_circle( 755, 880, 25, MLV_COLOR_YELLOW );

	MLV_draw_rectangle(550, 855, 50, 50, MLV_COLOR_BLACK);
	MLV_draw_polygon( coordonnee3_x, coordonnee3_y, 3, MLV_COLOR_BLACK );
	MLV_draw_rectangle(670, 855, 50, 50, MLV_COLOR_BLACK);
	MLV_draw_circle( 755, 880, 25, MLV_COLOR_BLACK );

	/*BOUTON RETOUR*/

	MLV_draw_filled_rectangle(800, 900, 175, 75, MLV_COLOR_GREY);
	MLV_draw_rectangle(800, 900, 175, 75, MLV_COLOR_BLACK);
	MLV_draw_text_with_font(830, 920, "Retour", titre, MLV_COLOR_WHITE);

	MLV_actualise_window();


	while(instruction == 1){

		MLV_wait_mouse(&x, &y);

		if(x>= 800 && x<= 975 && y>= 900 && y<= 975){
			instruction = 0;
		}
	}

	MLV_free_font( Gros_titre );
	MLV_free_font( titre );
	MLV_free_font( phrase );

	affiche_menu();

	
}

void graph_temps(int temps){
    MLV_Font* phrase = MLV_load_font( "Deqboza.ttf" , 20 );
    char reste_temps[4];
    MLV_draw_filled_rectangle(700, 75, 200, 50, MLV_COLOR_SKYBLUE4);
    sprintf(reste_temps, "%d", temps);
    MLV_draw_text_with_font(715, 100, "Temps restant :", phrase, MLV_COLOR_WHITE);
    MLV_draw_text_with_font(830, 100, reste_temps, phrase, MLV_COLOR_WHITE);
    MLV_draw_text_with_font(865, 100, "secondes", phrase, MLV_COLOR_WHITE);
    MLV_actualise_window();
    MLV_free_font(phrase);
}





void jeu_graph(Liste *main_chaine,char pseudo_joueur[]){

    int score = 0;
    int width = 1000;
	int height = 1000;
    int hauteur = 800;
	int espace_suivant = 0;
	int espace_selection = 0;
    int compteur_selection = 0;

    int temps_max = 120;
 
 	int temps_1 = MLV_get_time()/1000;
	int temps_2 = 0;

    int temps_restant = temps_2 - temps_1;
  	
   
	MLV_draw_filled_rectangle( 0, 0, width, height, MLV_COLOR_SKYBLUE4 );
	MLV_actualise_window();
    
	MLV_draw_filled_rectangle(0, 775, 1000, 100, MLV_COLOR_GREY43);

    int forme;
    int couleur;
    int tab_formes_preview[5] ={MLV_get_random_integer(0,4),MLV_get_random_integer(0,4),MLV_get_random_integer(0,4),MLV_get_random_integer(0,4),MLV_get_random_integer(0,4)};
    int tab_couleur_preview[5] ={MLV_get_random_integer(0,4),MLV_get_random_integer(0,4),MLV_get_random_integer(0,4),MLV_get_random_integer(0,4),MLV_get_random_integer(0,4)};

    graph_tokens_preview(tab_formes_preview,tab_couleur_preview,&forme,&couleur);
    insertion_debut(forme,couleur,main_chaine);


    
    chainage_couleurs(main_chaine);
    chainage_formes(main_chaine);
    graph_all_tokens(main_chaine,&espace_suivant,&espace_selection,hauteur,&compteur_selection,tab_formes_preview,tab_couleur_preview);
    insertion_fin_button();
    insertion_debut_button();

    
    printf("\n");
    while (temps_restant < temps_max)
    {
    	printf("%d\n", temps_restant);
    	int temps_2 = MLV_get_time()/1000;

    	temps_restant = temps_2 - temps_1;

        graph_temps(temps_max-temps_restant);


        affiche_score(score);
        affiche_liste(*main_chaine);

        if (len_liste(*main_chaine,"Tokens")>11){
            break;
        }
        if(deletion_tokens(main_chaine) == 1){
            score = score +1;
            affiche_score(score);
            update_window(main_chaine,&espace_suivant,&espace_selection,hauteur,&compteur_selection,tab_formes_preview,tab_couleur_preview,score);
        }
        insertion_fin_button();
        insertion_debut_button();
        int x,y;
        MLV_wait_mouse(&x,&y);
        int pos = clic_to_position(x,y,main_chaine);
        printf("POSITION :%d\n",pos);
        if (pos == -1 )
        {
            if (insertion_debut_onclick(x,y) == 0)
            {
                graph_tokens_preview(tab_formes_preview,tab_couleur_preview,&forme,&couleur);
                insertion_debut(forme,couleur,main_chaine);
                chainage_couleurs(main_chaine);
                chainage_formes(main_chaine);
                update_window(main_chaine,&espace_suivant,&espace_selection,hauteur,&compteur_selection,tab_formes_preview,tab_couleur_preview,score);
                affiche_score(score);
            }
            if (insertion_fin_onclick(x,y) == 0)
            {
                graph_tokens_preview(tab_formes_preview,tab_couleur_preview,&forme,&couleur);
                insertion_fin(forme,couleur,main_chaine);
                chainage_couleurs(main_chaine);
                chainage_formes(main_chaine);
                update_window(main_chaine,&espace_suivant,&espace_selection,hauteur,&compteur_selection,tab_formes_preview,tab_couleur_preview,score);
                affiche_score(score);
            }   
            
            
        }
        
        if (pos != -1 )
        {

            
            update_window(main_chaine,&espace_suivant,&espace_selection,hauteur,&compteur_selection,tab_formes_preview,tab_couleur_preview,score);
            printf("Forme:%d,Couleur:%d\n",position_to_token(pos,main_chaine)->forme,position_to_token(pos,main_chaine)->couleur);
            bouton_decalage_formes(position_to_token(pos,main_chaine),pos);
            bouton_decalage_couleurs(position_to_token(pos,main_chaine),pos);
            insertion_fin_button();
            insertion_debut_button();
            int value_returned_by_dacalage_onlick = boutons_decalages_onclick(pos);
            if (value_returned_by_dacalage_onlick != -1)
            {
                
                if (value_returned_by_dacalage_onlick == 0)
                {
                    decalage_circulaire_formes(position_to_token(pos,main_chaine),main_chaine);
                    chainage_couleurs(main_chaine);
                    chainage_formes(main_chaine);
                    affiche_liste(*main_chaine);
                    update_window(main_chaine,&espace_suivant,&espace_selection,hauteur,&compteur_selection,tab_formes_preview,tab_couleur_preview,score);
                    affiche_score(score);
                }
                if (value_returned_by_dacalage_onlick == 1)
                {
                    decalage_circulaire_couleurs(position_to_token(pos,main_chaine),main_chaine);
                    chainage_couleurs(main_chaine);
                    chainage_formes(main_chaine);
                    affiche_liste(*main_chaine);
                    update_window(main_chaine,&espace_suivant,&espace_selection,hauteur,&compteur_selection,tab_formes_preview,tab_couleur_preview,score);
                    affiche_score(score);
                }
                
                
            }

 
            
            
            
            
        }
 
        
        

    }
    affiche_score_fin(&score);
    sauvegarde_score(score,pseudo_joueur);

    affiche_menu();

    

}


void demande_pseudo(char *pseudo,char pseudo_2[]){
	MLV_draw_filled_rectangle( 0, 0, 1000, 1000, MLV_COLOR_SKYBLUE4);
	MLV_Font* pseudo_font = MLV_load_font( "BabySchoolItalic.ttf" ,20);
	MLV_wait_input_box_with_font(250,250,350,300,MLV_COLOR_SKYBLUE4,MLV_COLOR_WHITE,MLV_COLOR_SKYBLUE4,"ENTREZ VOTRE PSEUDO : ",&pseudo,pseudo_font);
	
	
	strcpy(pseudo_2,pseudo);
	MLV_actualise_window();
	MLV_wait_milliseconds(100);

	
	free(pseudo_font);
	

}


void lire_histo(){
    int i, j, k;
    char recupere_texte[100];
    char recup_only_texte[100];

    MLV_Font* titre = MLV_load_font( "BabySchoolItalic.ttf" , 40 );
    MLV_Font* Gros_titre = MLV_load_font( "BabySchoolItalic.ttf" , 50 );

    MLV_draw_filled_rectangle( 0, 0, 1000, 1000, MLV_COLOR_SKYBLUE4);

    MLV_draw_text_with_font(400, 50, "Historique :", Gros_titre, MLV_COLOR_WHITE);
    for(i=0; i<5; i++){
        MLV_draw_line(395, 100+i, 645, 100+i, MLV_COLOR_WHITE);
    }

    FILE *fichier = fopen("score.txt", "r");

        if(fichier == NULL){

            MLV_draw_text_with_font(150, 500, "Aucune partie n'a été encore enregistrée", titre, MLV_COLOR_WHITE);

        }
        else{
            i = 0;

            while(fgets(recupere_texte, 99, fichier) != NULL){

                k = 0;

                for(j = 0; j<99; j++){
                    if(recupere_texte[j] != 10){/*Enlève /n à la fin de la ligne*/
                        recup_only_texte[k] = recupere_texte[j];
                        k++;
                    }

                }

                MLV_draw_text_with_font(20, 150+i, recup_only_texte, titre, MLV_COLOR_WHITE);

                i+=50;
            }

            fclose(fichier);
        }

    /*BOUTON RETOUR*/

    MLV_draw_filled_rectangle(800, 900, 175, 75, MLV_COLOR_GREY);
    MLV_draw_rectangle(800, 900, 175, 75, MLV_COLOR_BLACK);
    MLV_draw_text_with_font(830, 920, "Retour", titre, MLV_COLOR_WHITE);

    MLV_actualise_window();

    MLV_free_font( titre );
    MLV_free_font( Gros_titre );
}

void histo(){
    int histo = 1;
    int x, y;

    lire_histo();

    while(histo == 1){
        MLV_wait_mouse(&x, &y);
        if(x>= 800 && x<= 975 && y>= 900 && y<= 975){
            histo = 0;
        }
    }
}

void option(){
    int i, x, y;
    int option = 1;

    MLV_Font* titre = MLV_load_font( "BabySchoolItalic.ttf" , 40 );
    MLV_Font* Gros_titre = MLV_load_font( "BabySchoolItalic.ttf" , 50 );

    MLV_draw_filled_rectangle( 0, 0, 1000, 1000, MLV_COLOR_SKYBLUE4);

    MLV_draw_text_with_font(410, 50, "Options :", Gros_titre, MLV_COLOR_WHITE);
    for(i=0; i<5; i++){
        MLV_draw_line(405, 100+i, 600, 100+i, MLV_COLOR_WHITE);
    }

    MLV_draw_text_with_font(420, 470, "A venir ...", titre, MLV_COLOR_WHITE);

    /*BOUTON RETOUR*/

    MLV_draw_filled_rectangle(800, 900, 175, 75, MLV_COLOR_GREY);
    MLV_draw_rectangle(800, 900, 175, 75, MLV_COLOR_BLACK);
    MLV_draw_text_with_font(830, 920, "Retour", titre, MLV_COLOR_WHITE);

    MLV_actualise_window();

    while(option == 1){
        MLV_wait_mouse(&x, &y);
        if(x>= 800 && x<= 975 && y>= 900 && y<= 975){
            option = 0;
        }
    }

    MLV_actualise_window();

    MLV_free_font( titre );
    MLV_free_font( Gros_titre );

    

}

void navigue_menu(int *quitter){
    int x,y;
    Liste main_chaine = NULL;
    char *pseudo_ptr=NULL,pseudo_2[25];


    while(*quitter == 0){

		MLV_wait_mouse(&x, &y);

		if(x>= 300 && x<= 700 && y>= 200 && y<= 300){
            demande_pseudo(pseudo_ptr,pseudo_2);
			jeu_graph(&main_chaine,pseudo_2);
            libere_liste(main_chaine);

            main_chaine = NULL;
            
          

			
		}
		else if(x>= 300 && x<= 700 && y>= 350 && y<= 450){
			histo();
            affiche_menu();
		}
		else if(x>= 300 && x<= 700 && y>= 500 && y<= 600){
			*quitter = 1;	
		}
		else if(x>= 0 && x<= 200 && y>= 850 && y<= 1000){
			option();
            affiche_menu();
		}
		else if(x>= 800 && x<= 1000 && y>= 850 && y<= 1000){
            regles();

		}
	}

}
void jeu_ascii(Liste *main_chaine){
    int choix;
    int score = 0;
    insertion_debut(MLV_get_random_integer(0,4),MLV_get_random_integer(0,4),main_chaine);
    affiche_liste(*main_chaine);
    printf("\n");
    while (1)
    {
        
        printf("\nINSERSTION DEBUT ? TAPEZ 0 INSERTION FIN ? TAPEZ 1\n");
        scanf("%d",&choix);
   
        
        if (choix == 0)
        {
            insertion_debut(MLV_get_random_integer(0,4),MLV_get_random_integer(0,4),main_chaine);
            affiche_liste(*main_chaine);
            if (deletion_tokens(main_chaine) == 1){
                affiche_liste(*main_chaine);
                score = 1;

            }
           
            
        }
        if(choix == 1){
            insertion_fin(MLV_get_random_integer(0,4),MLV_get_random_integer(0,4),main_chaine);
            affiche_liste(*main_chaine);
            if (deletion_tokens(main_chaine) == 1){
                affiche_liste(*main_chaine);
                score = 1;

            }
            
           
            

        }
        if (score == 1){  /* augmente le score si tu veux jouer plus longtemps*/
            break;
        }
        
        
    }
    printf("VOUS AVEZ GAGNE !\n");
    libere_liste(*main_chaine);

    
}

int main(int argc, char const *argv[]){

    MLV_create_window( "Animation", "anime token",1000,1000);

    int quitter = 0;

    while(quitter == 0 ){
    	affiche_menu();
    	navigue_menu(&quitter);
    }

	MLV_free_window();
  
    return 0;
}