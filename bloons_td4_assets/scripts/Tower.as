package
{
   import flash.display.*;
   import flash.events.*;
   import flash.text.*;
   
   [Embed(source="/_assets/assets.swf", symbol="symbol110")]
   public class Tower extends MovieClip
   {
      
      public var rankchevron_mc:MovieClip;
      
      public var inner:MovieClip;
      
      public var mortaraim:MovieClip;
      
      public var hitbit:MovieClip;
      
      public var moneygain:MovieClip;
      
      public var game:BTD4;
      
      public var attackRate:int;
      
      public var timeSinceLastShot:int;
      
      public var type:String;
      
      public var attackRadius:int;
      
      public var radiusmc:MovieClip;
      
      public var arsq:Number;
      
      public var target:Bloon;
      
      public var moabkill:Boolean;
      
      public var scatterVal:int;
      
      public var isspread:Boolean;
      
      public var upgradeNum:int;
      
      public var spentonme:int;
      
      public var freezeLen:int;
      
      public var glueLen:int;
      
      public var pierceMax:int;
      
      public var shootPower:Number;
      
      public var towerName:String;
      
      public var bulletScale:Number;
      
      public var icebreak:Boolean;
      
      public var leadbreak:Boolean;
      
      public var laser:Boolean;
      
      public var AImode:String;
      
      public var transformed:Boolean;
      
      public var beaconRadius:Boolean;
      
      public var beaconRate:Boolean;
      
      public var seeInvis:Boolean;
      
      public var income:int;
      
      public var popcount:int;
      
      public var BEACON_RANGE_FACTOR:* = 1.2;
      
      public var BEACON_RATE_FACTOR:* = 0.85;
      
      public var oldFrame:int;
      
      public var innerRotation:Number;
      
      public var lastBul:Bullet;
      
      public var bulHitRadius:Number;
      
      public var ug4_unlock_order:int;
      
      public var scatter:Number = 0;
      
      public var targetArray:Array;
      
      public var specialCooldown:int = 0;
      
      public var timeSinceSpecial:int = 0;
      
      public function Tower()
      {
         super();
         this.bulHitRadius = 0;
         this.popcount = 0;
         this.beaconRadius = this.beaconRate = false;
         this.leadbreak = false;
         this.transformed = false;
         this.freezeLen = 0;
         this.pierceMax = 1;
         this.icebreak = false;
         this.bulletScale = 1;
         this.upgradeNum = 0;
         this.income = 0;
         this.moabkill = false;
         this.seeInvis = false;
         this.isspread = false;
         this.scatterVal = 0;
         this.towerName = "none";
         this.laser = false;
         this.type = "none";
         this.attackRate = 9999999999;
         this.timeSinceLastShot = 0;
         this.AImode = "first";
         addEventListener(MouseEvent.MOUSE_DOWN,this.Press);
         cacheAsBitmap = true;
      }
      
      internal function Press(param1:MouseEvent) : *
      {
         if(this.game.currentTool == "none")
         {
            this.game.SelectTower(this);
         }
      }
      
      internal function Init(param1:Boolean = false) : *
      {
         this.convertTo(this.type);
         this.target = null;
         this.radiusmc.visible = false;
         this.game.SelectTower(this,param1);
      }
      
      public function convertTo(param1:String) : *
      {
         switch(param1)
         {
            case "dart":
               this.attackRate = 33;
               this.attackRadius = this.game.RANGE_DART;
               this.spentonme = this.game.GetPrice(this.game.COST_DART);
               this.shootPower = 23;
               this.bulHitRadius = 6;
               this.towerName = "Dart Monkey";
               this.ug4_unlock_order = 19;
               break;
            case "gluetower":
               this.attackRate = 35;
               this.bulHitRadius = 10;
               this.attackRadius = this.game.RANGE_GLUE;
               this.spentonme = this.game.GetPrice(this.game.COST_GLUETOWER);
               this.shootPower = 15;
               this.glueLen = 400;
               this.icebreak = this.leadbreak = true;
               this.towerName = "Glue Gunner";
               this.ug4_unlock_order = 25;
               break;
            case "boomerang":
               this.attackRate = 50;
               this.bulHitRadius = 15;
               this.pierceMax = 3;
               this.attackRadius = this.game.RANGE_BOOMERANG;
               this.spentonme = this.game.GetPrice(this.game.COST_BOOMERANG);
               this.shootPower = 0;
               this.towerName = "Boomerang Thrower";
               this.ug4_unlock_order = 20;
               break;
            case "tack":
               this.attackRate = 58;
               this.attackRadius = this.game.RANGE_TACK;
               this.isspread = true;
               this.spentonme = this.game.GetPrice(this.game.COST_TACK);
               this.shootPower = 10;
               this.towerName = "Tack Shooter";
               this.pierceMax = 1;
               this.ug4_unlock_order = 22;
               break;
            case "bomb":
               this.attackRate = 54;
               this.shootPower = 13;
               this.bulHitRadius = 11;
               this.attackRadius = this.game.RANGE_BOMB;
               this.towerName = "Bomb Tower";
               this.spentonme = this.game.GetPrice(this.game.COST_BOMB);
               this.pierceMax = 18;
               this.icebreak = true;
               this.leadbreak = true;
               this.ug4_unlock_order = 17;
               break;
            case "mortar":
               this.attackRate = 80;
               this.shootPower = 0;
               this.bulHitRadius = 80;
               this.towerName = "Mortar Tower";
               this.spentonme = this.game.GetPrice(this.game.COST_MORTAR);
               this.pierceMax = 40;
               this.icebreak = true;
               this.leadbreak = true;
               this.scatterVal = 50;
               this.mortaraim.width = this.mortaraim.height = this.scatterVal * 2;
               this.ug4_unlock_order = 23;
               break;
            case "monkeyace":
               this.attackRate = 80;
               this.shootPower = 8;
               this.attackRadius = this.game.RANGE_PLANE;
               this.towerName = "Monkey Ace";
               this.spentonme = this.game.GetPrice(this.game.COST_PLANE);
               this.pierceMax = 10;
               this.ug4_unlock_order = 27;
               break;
            case "ship":
               this.attackRate = 35;
               this.shootPower = 15;
               this.attackRadius = this.game.RANGE_SHIP;
               this.towerName = "Monkey Buccaneer";
               this.spentonme = this.game.GetPrice(this.game.COST_SHIP);
               this.pierceMax = 5;
               this.bulHitRadius = 5;
               this.bulletScale = 1;
               this.ug4_unlock_order = 21;
               break;
            case "wizard":
               this.attackRate = 38;
               this.shootPower = 16;
               this.attackRadius = this.game.RANGE_WIZARD;
               this.towerName = "Monkey Apprentice";
               this.spentonme = this.game.GetPrice(this.game.COST_WIZARD);
               this.pierceMax = 2;
               this.bulHitRadius = 10;
               this.bulletScale = 1;
               this.ug4_unlock_order = 29;
               break;
            case "spikeopult":
               this.attackRate = 54;
               this.shootPower = 11;
               this.bulHitRadius = 8;
               this.attackRadius = this.game.RANGE_SPIKEOPULT;
               this.towerName = "Spike-o-pult";
               this.pierceMax = 18;
               this.bulletScale = 1;
               this.ug4_unlock_order = 19;
               break;
            case "ice":
               this.attackRate = 85;
               this.bulHitRadius = this.game.RANGE_ICE;
               this.attackRadius = this.game.RANGE_ICE;
               this.towerName = "Ice Tower";
               this.spentonme = this.game.GetPrice(this.game.COST_ICE);
               this.bulletScale = 0.8;
               this.freezeLen = 50;
               this.pierceMax = 40;
               this.ug4_unlock_order = 24;
               break;
            case "super":
               this.attackRate = 2;
               this.shootPower = 20;
               this.attackRadius = this.game.RANGE_SUPER;
               this.towerName = "Super Monkey";
               this.spentonme = this.game.GetPrice(this.game.COST_SUPER);
               this.pierceMax = 1;
               this.ug4_unlock_order = 30;
               break;
            case "dartlinggun":
               this.attackRate = 7;
               this.shootPower = 25;
               this.attackRadius = this.game.RANGE_DARTLINGGUN;
               this.towerName = "Dartling Gun";
               this.spentonme = this.game.GetPrice(this.game.COST_DARTLINGGUN);
               this.pierceMax = 2;
               this.ug4_unlock_order = 33;
               this.scatter = 0.45;
               break;
            case "spikefactory":
               this.attackRate = 80;
               this.shootPower = 20;
               this.attackRadius = this.game.RANGE_SPIKEFACTORY;
               this.towerName = "Spike Factory";
               this.spentonme = this.game.GetPrice(this.game.COST_SPIKEFACTORY);
               this.pierceMax = 5;
               this.ug4_unlock_order = 34;
               this.scatter = 0.15;
               this.setTrackTarget();
               break;
            case "beacon":
               this.attackRate = 60;
               this.shootPower = 20;
               this.attackRadius = this.game.RANGE_BEACON;
               this.towerName = "Monkey Beacon";
               this.spentonme = this.game.GetPrice(this.game.COST_BEACON);
               this.pierceMax = 0;
               this.CalcRadius();
               this.doBeaconUpdate();
               this.ug4_unlock_order = 18;
               break;
            case "money":
               this.attackRadius = 20;
               this.towerName = "Banana Farm";
               this.spentonme = this.game.GetPrice(this.game.COST_MONEYTOWER);
               this.pierceMax = 0;
               this.income = 80;
               this.ug4_unlock_order = 28;
         }
         this.radiusmc.width = this.radiusmc.height = this.attackRadius * 2;
         this.CalcRadius();
      }
      
      internal function setTrackTarget() : *
      {
         var _loc2_:int = 0;
         this.targetArray = new Array();
         var _loc1_:int = 0;
         while(_loc1_ < this.game.tracks.length)
         {
            _loc2_ = 0;
            while(_loc2_ < this.game.tracks[_loc1_].nodes.length)
            {
               if(Helpers.getDistSq(this.game.tracks[_loc1_].nodes[_loc2_].x,this.game.tracks[_loc1_].nodes[_loc2_].y,x,y) < this.attackRadius * this.attackRadius)
               {
                  this.targetArray.push(this.game.tracks[_loc1_].nodes[_loc2_]);
               }
               _loc2_++;
            }
            _loc1_++;
         }
      }
      
      internal function CalcRadius() : *
      {
         this.arsq = this.attackRadius * this.attackRadius;
         if(this.type == "monkeyace")
         {
            this.radiusmc.width = this.radiusmc.height = 0;
            return;
         }
         if(this.beaconRadius)
         {
            this.radiusmc.width = this.radiusmc.height = this.attackRadius * 2 * this.BEACON_RANGE_FACTOR;
         }
         else
         {
            this.radiusmc.width = this.radiusmc.height = this.attackRadius * 2;
         }
      }
      
      internal function Update() : *
      {
         if(this.type == "money" || !this.game.ingame)
         {
            return;
         }
         ++this.timeSinceLastShot;
         if(this.game.ff)
         {
            ++this.timeSinceLastShot;
         }
         if(this.specialCooldown)
         {
            var _loc2_:* = this;
            var _loc3_:* = _loc2_.timeSinceSpecial + 1;
            _loc2_.timeSinceSpecial = _loc3_;
            if(this.game.ff)
            {
               ++this.timeSinceSpecial;
            }
            if(this.timeSinceSpecial > this.specialCooldown)
            {
               this.doSpecial();
               this.timeSinceSpecial = 0;
            }
         }
         var _loc1_:* = this.attackRate;
         if(this.beaconRate)
         {
            _loc1_ *= this.BEACON_RATE_FACTOR;
            _loc1_ = Math.ceil(_loc1_);
            if(_loc1_ < 1)
            {
               _loc1_ = 1;
            }
         }
         if(this.timeSinceLastShot > _loc1_)
         {
            this.Shoot();
         }
      }
      
      internal function doSpecial() : *
      {
         Helpers.waitForSomething(750,this.finishSpecial);
      }
      
      internal function finishSpecial() : *
      {
         var _loc2_:int = 0;
         var _loc3_:Object = null;
         var _loc4_:int = 0;
         var _loc5_:MovieClip = null;
         var _loc1_:int = 0;
         while(_loc1_ < 21)
         {
            _loc2_ = 0;
            while(_loc2_ < 21)
            {
               _loc3_ = new Object();
               _loc3_.x = _loc1_ * 25;
               _loc3_.y = _loc2_ * 25;
               _loc4_ = 0;
               while(_loc4_ < this.game.pathhitmc.numChildren)
               {
                  _loc5_ = this.game.pathhitmc.getChildAt(_loc4_);
                  if(_loc5_ is Pathhit && _loc5_.name.indexOf("zorp") == -1)
                  {
                     if(_loc5_.hitTestPoint(_loc3_.x,_loc3_.y))
                     {
                        this.game.ShootBullet(this,null,_loc3_.x,_loc3_.y,"spikestorm");
                     }
                  }
                  _loc4_++;
               }
               _loc2_++;
            }
            _loc1_++;
         }
         if(this.inner)
         {
            this.inner.arm.gotoAndPlay(2);
         }
      }
      
      public function hideMortarAim() : *
      {
         if(this.type == "mortar")
         {
            if(this.game.currentTower == this)
            {
               this.mortaraim.visible = false;
            }
         }
      }
      
      public function showMortatAim() : *
      {
         if(this.type == "mortar")
         {
            if(this.game.currentTower == this)
            {
               this.mortaraim.visible = true;
            }
         }
      }
      
      public function doBeaconUpdate() : *
      {
         var _loc2_:Tower = null;
         var _loc3_:* = undefined;
         if(this.upgradeNum >= 2 && this.game.monkeystorm.currentFrame == 1)
         {
            this.game.stormready = true;
         }
         var _loc1_:int = 0;
         while(_loc1_ < this.game.towerlist.length)
         {
            _loc2_ = this.game.towerlist[_loc1_];
            if(_loc2_.type != "beacon")
            {
               _loc3_ = Helpers.getDistSq(_loc2_.x,_loc2_.y,x,y);
               if(_loc3_ < this.arsq)
               {
                  _loc2_.beaconRadius = true;
                  if(this.upgradeNum >= 2)
                  {
                     _loc2_.beaconRate = true;
                  }
                  if(this.upgradeNum >= 3)
                  {
                     _loc2_.seeInvis = true;
                  }
               }
               _loc2_.CalcRadius();
            }
            _loc1_++;
         }
      }
      
      public function doCamoSeeUpdate() : *
      {
         var _loc1_:Tower = null;
         var _loc2_:* = undefined;
         for each(_loc1_ in this.game.towerlist)
         {
            _loc2_ = Helpers.getDistSq(_loc1_.x,_loc1_.y,x,y);
            if(_loc2_ < this.arsq)
            {
               _loc1_.seeInvis = true;
            }
         }
      }
      
      public function deleteBeacon() : *
      {
         var _loc1_:Tower = null;
         var _loc2_:* = undefined;
         for each(_loc1_ in this.game.towerlist)
         {
            this.game.stormready = false;
            if(_loc1_.type == "beacon")
            {
               continue;
            }
            _loc2_ = Helpers.getDistSq(_loc1_.x,_loc1_.y,x,y);
            if(_loc2_ < this.arsq)
            {
               _loc1_.beaconRadius = false;
               if(this.upgradeNum >= 2)
               {
                  _loc1_.beaconRate = false;
               }
               if(this.upgradeNum >= 3)
               {
                  _loc1_.seeInvis = false;
               }
            }
            _loc1_.CalcRadius();
         }
      }
      
      public function deleteCamoSee() : *
      {
         var _loc1_:Tower = null;
         var _loc2_:* = undefined;
         for each(_loc1_ in this.game.towerlist)
         {
            if(_loc1_.type == this.type)
            {
               continue;
            }
            _loc2_ = Helpers.getDistSq(_loc1_.x,_loc1_.y,x,y);
            if(_loc2_ < this.arsq)
            {
               _loc1_.seeInvis = false;
            }
         }
      }
      
      public function mortarLand() : *
      {
         this.game.ShootBullet(this,null);
      }
      
      internal function Shoot() : *
      {
         var _loc1_:Number = NaN;
         var _loc2_:Number = NaN;
         var _loc3_:Number = NaN;
         var _loc4_:int = 0;
         var _loc5_:String = null;
         if(this.type == "beacon")
         {
            this.doBeaconUpdate();
            return;
         }
         if((this.type == "ship" || this.type == "monkeyace") && this.upgradeNum >= 2 || this.type == "wizard" && this.game.premiumItems["crystalball"])
         {
            this.doCamoSeeUpdate();
         }
         if(this.type == "mortar")
         {
            this.timeSinceLastShot = 0;
            if(this.inner)
            {
               if(this.inner.arm.currentFrame < 3)
               {
                  this.inner.arm.gotoAndPlay(3);
               }
            }
            Helpers.waitForSomething(850,this.mortarLand);
         }
         else if(this.type == "dartlinggun")
         {
            this.timeSinceLastShot = 0;
            _loc1_ = this.game.mouseX - x;
            _loc2_ = this.game.mouseY - y;
            _loc3_ = Math.sqrt(_loc1_ * _loc1_ + _loc2_ * _loc2_);
            _loc1_ /= _loc3_;
            _loc2_ /= _loc3_;
            this.game.ShootBullet(this,null,_loc1_,_loc2_);
         }
         else if(this.type == "monkeyace")
         {
            this.timeSinceLastShot = 0;
            this.game.ShootBullet(this,null,0,1);
            this.game.ShootBullet(this,null,0.7,0.7);
            this.game.ShootBullet(this,null,1,0);
            this.game.ShootBullet(this,null,0.7,-0.7);
            this.game.ShootBullet(this,null,0,-1);
            this.game.ShootBullet(this,null,-0.7,-0.7);
            this.game.ShootBullet(this,null,-1,0);
            this.game.ShootBullet(this,null,-0.7,0.7);
            if(this.upgradeNum > 0)
            {
               this.game.ShootBullet(this,null,0,0,"pineapple");
            }
            if(this.upgradeNum > 3)
            {
               this.game.ShootBullet(this,null,0.38,0.92);
               this.game.ShootBullet(this,null,0.92,0.38);
               this.game.ShootBullet(this,null,0.92,-0.38);
               this.game.ShootBullet(this,null,0.38,-0.92);
               this.game.ShootBullet(this,null,-0.38,-0.92);
               this.game.ShootBullet(this,null,-0.92,-0.38);
               this.game.ShootBullet(this,null,-0.92,0.38);
               this.game.ShootBullet(this,null,-0.38,0.92);
            }
         }
         else if(this.type == "spikefactory")
         {
            this.timeSinceLastShot = 0;
            this.game.ShootBullet(this,null);
            if(this.inner)
            {
               this.inner.arm.gotoAndPlay(2);
            }
         }
         else
         {
            this.target = this.GetTarget();
            if(this.target)
            {
               this.timeSinceLastShot = 0;
               if(this.type == "tack" || this.type == "ice")
               {
                  this.target = null;
               }
               if(this.type == "tack" && this.upgradeNum < 4)
               {
                  this.game.ShootBullet(this,null,0,1);
                  this.game.ShootBullet(this,null,0.7,0.7);
                  this.game.ShootBullet(this,null,1,0);
                  this.game.ShootBullet(this,null,0.7,-0.7);
                  this.game.ShootBullet(this,null,0,-1);
                  this.game.ShootBullet(this,null,-0.7,-0.7);
                  this.game.ShootBullet(this,null,-1,0);
                  this.game.ShootBullet(this,null,-0.7,0.7);
               }
               else if(this.type == "wizard")
               {
                  _loc4_ = Helpers.random(this.upgradeNum);
                  _loc5_ = "wizard";
                  this.shootPower = 15;
                  switch(_loc4_)
                  {
                     case 2:
                        _loc5_ = "fireball";
                        this.shootPower = 12;
                        break;
                     case 3:
                     case 4:
                        _loc5_ = "tornado";
                        this.shootPower = 5;
                  }
                  if(this.upgradeNum == 4 && _loc5_ == "tornado")
                  {
                     _loc5_ = "tempest";
                  }
                  this.game.ShootBullet(this,this.target,0,0,_loc5_);
               }
               else if(this.type == "boomerang" && this.game.premiumItems["doublerang"] == 1)
               {
                  this.game.ShootBullet(this,this.target,0,0,"none",true);
               }
               else
               {
                  this.game.ShootBullet(this,this.target);
               }
               if(this.type == "ship" && this.upgradeNum > 0)
               {
                  this.game.ShootBullet(this,null,Math.cos((rotation - 120) * Math.PI / 180),Math.sin((rotation - 120) * Math.PI / 180),"grape");
                  this.game.ShootBullet(this,null,Math.cos((rotation - 60) * Math.PI / 180),Math.sin((rotation - 60) * Math.PI / 180),"grape");
                  this.game.ShootBullet(this,null,Math.cos((rotation - 105) * Math.PI / 180),Math.sin((rotation - 105) * Math.PI / 180),"grape");
                  this.game.ShootBullet(this,null,Math.cos((rotation - 75) * Math.PI / 180),Math.sin((rotation - 75) * Math.PI / 180),"grape");
               }
            }
         }
      }
      
      internal function GetTarget() : *
      {
         var _loc1_:Bloon = null;
         var _loc3_:Bloon = null;
         var _loc4_:Number = NaN;
         var _loc5_:Number = NaN;
         var _loc6_:* = undefined;
         var _loc7_:* = undefined;
         var _loc2_:Number = 0;
         switch(this.AImode)
         {
            case "first":
            case "high":
               _loc2_ = 0;
               break;
            case "last":
            case "low":
               _loc2_ = 10000;
         }
         for each(_loc3_ in this.game.bloons)
         {
            if(_loc3_.popped)
            {
               continue;
            }
            if(Boolean(_loc3_.glued) && this.type == "gluetower")
            {
               continue;
            }
            if(!this.icebreak)
            {
               if(_loc3_.frozen)
               {
                  continue;
               }
            }
            if(_loc3_.rank == 11 && !this.seeInvis)
            {
               continue;
            }
            _loc4_ = _loc3_.x;
            _loc5_ = _loc3_.y;
            _loc6_ = Helpers.getDistSq(_loc4_,_loc5_,x,y);
            _loc7_ = this.arsq;
            if(this.beaconRadius)
            {
               _loc7_ *= this.BEACON_RANGE_FACTOR;
            }
            if(_loc6_ >= _loc7_)
            {
               continue;
            }
            switch(this.AImode)
            {
               case "first":
                  if(_loc3_.prog > _loc2_)
                  {
                     _loc2_ = Number(_loc3_.prog);
                     _loc1_ = _loc3_;
                  }
                  break;
               case "last":
                  if(_loc3_.prog < _loc2_)
                  {
                     _loc2_ = Number(_loc3_.prog);
                     _loc1_ = _loc3_;
                  }
                  break;
               case "high":
                  if(_loc3_.rank > _loc2_)
                  {
                     _loc2_ = Number(_loc3_.rank);
                     _loc1_ = _loc3_;
                  }
                  break;
               case "low":
                  if(_loc3_.rank < _loc2_)
                  {
                     _loc2_ = Number(_loc3_.rank);
                     _loc1_ = _loc3_;
                  }
            }
         }
         return _loc1_;
      }
      
      internal function GetSpeedRating() : *
      {
         if(this.attackRate < 4)
         {
            return "hypersonic";
         }
         if(this.attackRate >= 4 && this.attackRate < 24)
         {
            return "very fast";
         }
         if(this.attackRate >= 24 && this.attackRate < 40)
         {
            return "fast";
         }
         if(this.attackRate >= 40 && this.attackRate < 60)
         {
            return "medium";
         }
         if(this.attackRate >= 60 && this.attackRate < 100)
         {
            return "slow";
         }
         if(this.attackRate >= 100)
         {
            return "very slow";
         }
      }
   }
}

