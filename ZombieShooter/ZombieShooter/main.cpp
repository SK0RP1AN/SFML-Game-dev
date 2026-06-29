#include <SFML/Graphics.hpp>
#include<iostream>
#include<vector>

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "ZombieShooter");
    sf::Texture Background("assets/bgz.png", false, sf::IntRect({0,0}, {800,600}));
    sf::Sprite Backsprite(Background);
    
    
    sf::Texture Rifle("assets/rifle.png");
    
    sf::Texture Shotgun("assets/shotgun.png");
    
    sf::Texture RA("assets/Rammo.png");
    sf::Texture HA("assets/Sammo.png");
    
    sf::Texture Zombie1("assets/Zombie.png");
    
    sf::Texture Character("assets/char.png");
    sf::Texture BulletT("assets/bullet.png");
    
    
    sf::RectangleShape Player(sf::Vector2f(90.f, 110.f));
    Player.setPosition(sf::Vector2f(400.f,250.f));
    Player.setTexture(&Character);
    
    sf::Font font("fonts/Anton-Regular.ttf");
    sf::Text Ammo(font);
    sf::Text lowA(font);
    
    
    
    //sf::RectangleShape S_Drop({40.f,40.f});
    
    sf::RectangleShape weaponIcon(sf::Vector2f(100.f,80.f));
    weaponIcon.setPosition(sf::Vector2f(20.f,40.f));
    
    weaponIcon.setTexture(&Rifle);
    
    sf::Text Health(font);
    
    
    int current_gun = 0;
    
    struct weapons{
        std::string name;
        int Tammo;
        int Cammo;
        float damage;
    };
    
    struct drop{
        sf::RectangleShape stuff;
        int Weapon_Type;
        
    };
    
    
    struct Bullet{
        sf::RectangleShape shape;
        float speed;
        float damage;
    };
    
    struct zombies{
        sf::RectangleShape Zshape;
        float Zspeed;
        float health;
        int Zombie_damage;
        
    };
    
    struct OnScreen{
        sf::Text OnText;
        
    };
    
    weapons rifle;
    rifle.name = "M24";
    rifle.Tammo = 90;
    rifle.Cammo =30;
    rifle.damage = 30;
    
    weapons shotG;
    shotG.name= "PUMP";
    shotG.Tammo =10;
    shotG.Cammo = 2;
    shotG.damage = 100;
    
    float Zcooldown = 0 ;
    int ammocount = 30;
    int XtraAmmo = 90;
    
    int Z_death = 0;
    int Z_pos;
    
    std::vector<Bullet> bullets;
    
    std::vector<zombies> ZO;
    
    
    std::vector<drop> DROP;
    
    std::vector<OnScreen> TextT;
    
    std::vector<weapons> weapon;
    weapon.push_back(rifle);
    weapon.push_back(shotG);
    
    
    float cooldown = 0;
    
    int Player_Health = 100;
    
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        cooldown++;
        Zcooldown++;
        
        int randNum = rand()%100 + 1;
        int Gun_Rand = rand()%100 + 1;
        int Z_spawn = rand()%100 +1;
        
        int Px = Player.getPosition().x;
        XtraAmmo = weapon[current_gun].Tammo;
        ammocount = weapon[current_gun].Cammo;
        
        
        Health.setString("Health: "+ std::to_string(Player_Health));
        Health.setCharacterSize(40);
        Health.setPosition(sf::Vector2f(140.f,50.f));
        
        
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q)){
            weaponIcon.setTexture(&Rifle);
            current_gun = 0;
            
        }
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)){
            weaponIcon.setTexture(&Shotgun);
            current_gun = 1;
        }
        
        
        Ammo.setString("AMMO:"+ std::to_string(weapon[current_gun].Cammo) + "/" +std::to_string(weapon[current_gun].Tammo));
        Ammo.setPosition(sf::Vector2f(580.f,50.f));
        Ammo.setCharacterSize(40);
        
        if(ammocount >0){
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift)&&cooldown>1000){
                Bullet newbullet;
                newbullet.shape.setSize({10.f,5.f});
                newbullet.speed =1.f;
                newbullet.shape.setPosition(sf::Vector2f(Px+10.f,265.f));
                newbullet.shape.setFillColor(sf::Color::Yellow);
                newbullet.shape.setTexture(&BulletT);
                newbullet.damage = weapon[current_gun].damage;
                bullets.push_back(newbullet);
                cooldown =0 ;
                weapon[current_gun].Cammo--;
            }
        }
        if(ammocount == 0){
            lowA.setString("RELOAD");
            lowA.setCharacterSize(30);
            lowA.setPosition(sf::Vector2f(600.f,90.f));
        }
        else{
            lowA.setString(" ");
        }
        
        if((XtraAmmo>0&&ammocount<30 ) || (XtraAmmo > 0 && ammocount<2)){
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R)){
                
                
                if(current_gun ==0){
                    int temp =0 ;
                    temp = 30 - weapon[current_gun].Cammo;
                    int y = weapon[current_gun].Tammo -temp;
                    if(y>0){
                        weapon[current_gun].Cammo+= temp;
                        weapon[current_gun].Tammo-=temp;
                    }
                }
                if(current_gun==1){
                    int temp =0 ;
                    temp = 2 - weapon[current_gun].Cammo;
                    int y =weapon[current_gun].Tammo -temp;
                    if(y>0){
                        weapon[current_gun].Cammo += temp;
                        weapon[current_gun].Tammo -=temp;
                        
                    }
                }
                
                
            }
        }
        
        for(int i=0; i<bullets.size(); i++){
            bullets[i].shape.move(sf::Vector2f(bullets[i].speed,0.f));
        }
        
        
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)){
            Player.move(sf::Vector2f(+0.1f,0.f));
        }
        
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)){
            Player.move(sf::Vector2f(-0.1f,0.f));
        }
        
        if(Px<=0){
            Player.move(sf::Vector2f(+0.1f,0.f));
        }
        if(Px>=800){
            Player.move(sf::Vector2f(-0.1f,0.f));
        }
        
        if(Z_spawn>=0 &&Z_spawn<= 50){
            if(Zcooldown >5000){
                zombies zombie;
                zombie.Zshape.setSize({90.f,110.f});
                zombie.Zspeed = -0.1f;
                zombie.health = 100;
                zombie.Zshape.setPosition({810.f,250.f});
                zombie.Zshape.setTexture(&Zombie1);
                zombie.Zombie_damage = 20;
                ZO.push_back(zombie);
                Zcooldown =0;}
        }
        if(Z_spawn >= 60 && Z_spawn <=80){
            if(Zcooldown >5000){
                zombies Tyrant;
                Tyrant.Zshape.setSize({120.f,210.f});
                Tyrant.Zspeed = -0.05f;
                Tyrant.health = 600;
                Tyrant.Zshape.setPosition({810.f,150.f});
                Tyrant.Zshape.setTexture(&Zombie1);
                Tyrant.Zombie_damage =100;
                ZO.push_back(Tyrant);
                Zcooldown =0;}
            
        }
        
        
        for(int i = 0; i<ZO.size();i++){
            ZO[i].Zshape.move({ZO[i].Zspeed,0.f});
        }
        
        
        for(int i = 0; i<bullets.size(); i++){
            for(int j= 0; j<ZO.size();j++){
                if(bullets[i].shape.getGlobalBounds().findIntersection(ZO[j].Zshape.getGlobalBounds())){
                    ZO[j].health -= weapon[current_gun].damage;
                    bullets.erase(bullets.begin()+i);
                    if(ZO[j].health <= 0 ){
                        Z_death++;
                        Z_pos= ZO[j].Zshape.getPosition().x;
                        if(randNum>=0&& randNum <=30){
                            if(Gun_Rand>=0&&Gun_Rand<=50){
                                drop RifleAmmo;
                                RifleAmmo.Weapon_Type = 0;
                                RifleAmmo.stuff.setSize({40.f,40.f});
                                RifleAmmo.stuff.setTexture(&RA);
                                RifleAmmo.stuff.setPosition(sf::Vector2f(Z_pos,300.f));
                                DROP.push_back(RifleAmmo);
                                
                               }
                            
                            if(Gun_Rand>50&&Gun_Rand<=100){
                                drop ShotAmmo;
                                ShotAmmo.Weapon_Type = 1;
                                ShotAmmo.stuff.setSize({40.f,40.f});
                                ShotAmmo.stuff.setTexture(&HA);
                                ShotAmmo.stuff.setPosition(sf::Vector2f(Z_pos,300.f));
                                DROP.push_back(ShotAmmo);
                                
                             }
                            }
                        ZO.erase(ZO.begin()+j);
                    }
                    break;
                }
            }
        }
        
        for(int i= static_cast<int>(DROP.size()) - 1; i>=0; i--){
            if(Player.getGlobalBounds().findIntersection(DROP[i].stuff.getGlobalBounds())){
                if(DROP[i].Weapon_Type == 0){
                    weapon[0].Tammo +=10;
                    DROP.erase(DROP.begin()+i);
                }
                if(DROP[i].Weapon_Type == 1){
                    weapon[1].Tammo += 4;
                    DROP.erase(DROP.begin()+i);
                }
                
                
            }
        }
        
        
        for(int j=0; j<ZO.size();j++){
            if(Player.getGlobalBounds().findIntersection(ZO[j].Zshape.getGlobalBounds())){
                Player_Health -= ZO[j].Zombie_damage;
                ZO.erase(ZO.begin()+j);
                break;
            }
                }
        
        

            
            
            window.clear();
            
            window.draw(Backsprite);
            
            
            for(int i = 0; i<ZO.size();i++){
                window.draw(ZO[i].Zshape);
            }
            
            for(int j=0; j<bullets.size(); j++){
                window.draw(bullets[j].shape);
            }
            for(int j=0; j<DROP.size(); j++){
                window.draw(DROP[j].stuff);
            }
            
            
            window.draw(weaponIcon);
            window.draw(Health);
            window.draw(lowA);
            window.draw(Player);
            window.draw(Ammo);
            window.display();
        }
    }

