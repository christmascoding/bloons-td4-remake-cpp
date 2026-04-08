package
{
   import flash.display.*;
   import flash.events.*;
   import flash.text.*;
   
   [Embed(source="/_assets/assets.swf", symbol="symbol542")]
   public class Bullet extends MovieClip
   {
      
      public var inner:MovieClip;
      
      public var hitbit:MovieClip;
      
      internal var game:BTD4;
      
      internal var type:String;
      
      internal var alive:Boolean;
      
      internal var damage:int;
      
      internal var shooter:Tower;
      
      internal var vx:Number;
      
      internal var vy:Number;
      
      internal var lifespan:int;
      
      internal var timealive:int;
      
      internal var isspread:Boolean;
      
      internal var pierceCount:int;
      
      internal var pierceMax:int;
      
      internal var hashit:Boolean;
      
      internal var icebreak:Boolean;
      
      internal var leadbreak:Boolean;
      
      internal var initdone:Boolean;
      
      internal var exploded:Boolean;
      
      public var hitRadius:Number;
      
      public function Bullet()
      {
         super();
         this.vx = this.vy = 0;
         this.hitRadius = 0;
         this.hashit = false;
         this.alive = true;
         cacheAsBitmap = true;
         this.isspread = false;
         this.pierceCount = 0;
         this.icebreak = false;
         this.leadbreak = false;
      }
      
      internal function Init() : *
      {
         cacheAsBitmap = true;
         visible = true;
         if((this.type == "dart" || this.type == "super") && this.type != "laser")
         {
            this.inner.x += 6;
         }
         if(this.type == "ship")
         {
            if(this.inner)
            {
               this.inner.x += 10;
            }
         }
         this.timealive = 0;
         if(this.type != "mortar")
         {
            this.exploded = false;
         }
         if(this.shooter)
         {
            this.hitRadius = this.shooter.bulHitRadius;
         }
         switch(this.type)
         {
            case "dart":
               this.lifespan = 7;
               break;
            case "dartsplosion":
               this.lifespan = 7;
               this.pierceMax = 5;
               this.hitRadius = 20;
               this.leadbreak = true;
               this.icebreak = true;
               break;
            case "ship":
               this.lifespan = 20;
               this.hitRadius = 5;
               if(this.game.premiumItems["dreadnaught"])
               {
                  gotoAndStop(2);
                  this.leadbreak = true;
                  this.icebreak = true;
               }
               break;
            case "wizard":
               this.lifespan = 15;
               break;
            case "fireball":
               this.lifespan = 15;
               this.icebreak = true;
               this.leadbreak = true;
               break;
            case "tornado":
            case "tempest":
               this.lifespan = 55;
               this.hitRadius = 70;
               this.icebreak = true;
               this.leadbreak = true;
               break;
            case "grape":
               this.lifespan = 13;
               this.pierceMax = 1;
               if(this.shooter.upgradeNum == 4)
               {
                  this.pierceMax = 3;
               }
               break;
            case "gluetower":
               this.lifespan = 15;
               break;
            case "boomerang":
               this.lifespan = 26;
               if(this.shooter.upgradeNum > 3)
               {
                  this.lifespan = 40;
               }
               break;
            case "spikes":
               this.lifespan = 999999;
               this.pierceMax = 11;
               this.hitRadius = 20;
               this.vx = this.vy = 0;
               break;
            case "spikefactory":
               this.lifespan = 999999;
               this.hitRadius = 20;
               break;
            case "spikestorm":
               this.lifespan = Helpers.randomRange(100,200);
               this.hitRadius = 20;
               break;
            case "glue":
               this.lifespan = 999999;
               this.pierceMax = 20;
               this.hitRadius = 13;
               §§push(this);
               var _loc1_:int;
               this.vy = _loc1_ = 0;
               §§pop().vx = _loc1_;
               break;
            case "pineapple":
               this.lifespan = 999999;
               this.pierceMax = 40;
               this.icebreak = true;
               this.leadbreak = true;
               this.hitRadius = 75;
               this.vx = this.vy = 0;
               break;
            case "tack":
               this.lifespan = 7;
               break;
            case "frag":
               this.lifespan = 5;
               break;
            case "ice":
               this.lifespan = 10;
               break;
            case "spikeopult":
               this.lifespan = 40;
               break;
            case "firering":
               this.lifespan = 8;
               this.pierceMax = 60;
               this.leadbreak = this.icebreak = true;
               break;
            case "bomb":
               this.lifespan = 18;
               break;
            case "mortar":
               this.lifespan = 40;
               break;
            case "monkeyace":
               this.lifespan = 40;
               this.pierceMax = 10;
               break;
            case "dartlinggun":
               this.lifespan = 30;
               break;
            case "super":
            case "laser":
               this.lifespan = 20;
         }
         this.initdone = true;
      }
      
      public function DeleteMe() : *
      {
         this.alive = false;
         stop();
         if(this.type == "dart")
         {
            if(this.game.premiumItems["explosivedart"] == 1)
            {
               this.game.ShootBullet(this.shooter,null,0.01,0.01,"dartsplosion");
            }
         }
         this.game.RemoveBullet(this);
      }
      
      internal function Update() : *
      {
         if(!this.initdone)
         {
            this.Init();
            return;
         }
         if(this.game.ff)
         {
            ++this.timealive;
         }
         ++this.timealive;
         if(this.timealive > this.lifespan)
         {
            this.DeleteMe();
            return;
         }
         x += this.vx;
         y += this.vy;
         if(this.game.ff)
         {
            x += this.vx;
            y += this.vy;
         }
      }
   }
}

