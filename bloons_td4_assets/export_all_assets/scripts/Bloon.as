package
{
   import bitClip.*;
   import fl.transitions.*;
   import flash.display.*;
   import flash.events.*;
   import flash.geom.*;
   import flash.text.*;
   
   public class Bloon extends BitClipPlus
   {
      
      private static var bloon1Clip:MovieClip;
      
      private static var bloon2Clip:MovieClip;
      
      private static var bloon3Clip:MovieClip;
      
      private static var bloon4Clip:MovieClip;
      
      private static var bloon5Clip:MovieClip;
      
      private static var bloon6Clip:MovieClip;
      
      private static var bloon7Clip:MovieClip;
      
      private static var bloon8Clip:MovieClip;
      
      private static var bloon9Clip:MovieClip;
      
      private static var bloon10Clip:MovieClip;
      
      private static var bloon11Clip:MovieClip;
      
      private static var bloon12Clip:MovieClip;
      
      private static var bloon13Clip:MovieClip;
      
      private static var bloon14Clip:MovieClip;
      
      private static var glueClip12:MovieClip;
      
      private static var freezeClip12:MovieClip;
      
      private static var glueClip13:MovieClip;
      
      private static var freezeClip13:MovieClip;
      
      private static var glueClip14:MovieClip;
      
      private static var freezeClip14:MovieClip;
      
      internal var game:BTD4;
      
      internal var popped:Boolean;
      
      internal var index:int;
      
      internal var frozen:Boolean;
      
      internal var timeFrozen:int;
      
      public var timeGlued:int;
      
      internal var rank:int;
      
      internal var freezer:Tower;
      
      internal var gluer:Tower;
      
      internal var blewup:Boolean;
      
      internal var parentBlewUp:Boolean;
      
      internal var speed:Number;
      
      internal var maxspeed:Number;
      
      internal var frame:Number;
      
      internal var prog:Number;
      
      internal var glued:Boolean;
      
      internal var chilled:Boolean;
      
      internal var arctic:Boolean;
      
      internal var timeSinceLastWaypoint:int;
      
      internal var firstFrame:int;
      
      internal var done:Boolean;
      
      internal var hits:int;
      
      public var snapfrozen:Boolean;
      
      public var respawnMe:Boolean;
      
      public var inherited:Boolean;
      
      public var destNode:Point;
      
      public var destIndex:int;
      
      public var track:Track;
      
      public var vx:Number;
      
      public var vy:Number;
      
      public var bloonBusted:Boolean;
      
      public var hitCheck:Boolean;
      
      public var destAngle:Number;
      
      public var rotSpeed:Number;
      
      public var glue:BitClip;
      
      public var freeze:BitClip;
      
      public var radius:Number;
      
      public var popperBullet:Bullet;
      
      public var parentBloon:Bloon;
      
      public var blower:Bullet;
      
      public function Bloon(param1:int = 1)
      {
         var stopFunc:Function = null;
         var theframe:int = 0;
         var prank:int = param1;
         this.rotSpeed = 0;
         this.bloonBusted = false;
         if(bloon1Clip == null)
         {
            bloon1Clip = new Bloon_1();
            bloon2Clip = new Bloon_2();
            bloon3Clip = new Bloon_3();
            bloon4Clip = new Bloon_4();
            bloon5Clip = new Bloon_5();
            bloon6Clip = new Bloon_6();
            bloon7Clip = new Bloon_7();
            bloon8Clip = new Bloon_8();
            bloon9Clip = new Bloon_9();
            bloon10Clip = new Bloon_10();
            bloon11Clip = new Bloon_11();
            bloon12Clip = new Bloon_12();
            bloon13Clip = new Bloon_13();
            bloon14Clip = new Bloon_14();
            glueClip12 = bloon12Clip.glue;
            freezeClip12 = bloon12Clip.freeze;
            bloon12Clip.removeChild(glueClip12);
            bloon12Clip.removeChild(freezeClip12);
            glueClip13 = bloon13Clip.glue;
            freezeClip13 = bloon13Clip.freeze;
            bloon13Clip.removeChild(glueClip13);
            bloon13Clip.removeChild(freezeClip13);
            glueClip14 = bloon14Clip.glue;
            freezeClip14 = bloon14Clip.freeze;
            bloon14Clip.removeChild(glueClip14);
            bloon14Clip.removeChild(freezeClip14);
         }
         switch(prank)
         {
            case 1:
               definitionClip = bloon1Clip;
               break;
            case 2:
               definitionClip = bloon2Clip;
               break;
            case 3:
               definitionClip = bloon3Clip;
               break;
            case 4:
               definitionClip = bloon4Clip;
               break;
            case 5:
               definitionClip = bloon5Clip;
               break;
            case 6:
               definitionClip = bloon6Clip;
               break;
            case 7:
               definitionClip = bloon7Clip;
               break;
            case 8:
               definitionClip = bloon8Clip;
               break;
            case 9:
               definitionClip = bloon9Clip;
               break;
            case 10:
               definitionClip = bloon10Clip;
               break;
            case 11:
               definitionClip = bloon11Clip;
               break;
            case 12:
               definitionClip = bloon12Clip;
               break;
            case 13:
               rotateSteps = 20;
               definitionClip = bloon13Clip;
               this.rotSpeed = 0.18;
               break;
            case 14:
               rotateSteps = 20;
               definitionClip = bloon14Clip;
               this.rotSpeed = 0.08;
         }
         this.radius = clip.width * 0.6;
         if(prank > 12)
         {
            this.radius *= 2;
         }
         if(prank == 12)
         {
            this.glue = new BitClip(Bloon["glueClip" + prank],1);
            this.freeze = new BitClip(Bloon["freezeClip" + prank],1);
            this.glue.stop();
            this.freeze.stop();
            stopFunc = function(param1:BitClip):*
            {
               param1.stop();
            };
            this.freeze.setFrameAction(this.freeze.totalFrames,stopFunc);
         }
         super();
         if(prank == 12)
         {
            addChild(this.glue);
            addChild(this.freeze);
         }
         if(!animation.actions)
         {
            animation.actions = [];
            theframe = 6;
            if(prank == 12)
            {
               theframe = 11;
            }
            animation.actions[theframe] = function(param1:BitClip):*
            {
               param1.RemoveMe(true);
            };
         }
         this.rank = prank;
         this.prog = 0;
         this.timeSinceLastWaypoint = 0;
         this.snapfrozen = false;
         this.inherited = false;
         this.popped = false;
         this.frozen = false;
         this.blewup = false;
         this.glued = false;
         this.chilled = false;
         this.arctic = false;
         this.parentBlewUp = false;
         this.frame = 1;
         this.timeFrozen = 0;
         this.timeGlued = 0;
         this.destIndex = 0;
         this.firstFrame = 0;
         this.hits = 0;
         this.destAngle = 0;
         this.hitCheck = true;
         this.done = false;
         stop();
      }
      
      internal function random(param1:*) : *
      {
         return Math.floor(Math.random() * param1);
      }
      
      internal function Init() : *
      {
         switch(this.rank)
         {
            case 1:
               this.maxspeed = this.speed = 2;
               break;
            case 2:
               this.maxspeed = this.speed = 2.8;
               break;
            case 3:
               this.maxspeed = this.speed = 3.6;
               break;
            case 4:
               this.maxspeed = this.speed = 6.4;
               break;
            case 5:
               this.maxspeed = this.speed = 7;
               break;
            case 6:
               this.maxspeed = this.speed = 3.6;
               break;
            case 7:
               this.maxspeed = this.speed = 4;
               break;
            case 8:
               this.maxspeed = this.speed = 2;
               break;
            case 9:
               this.maxspeed = this.speed = 3.6;
               break;
            case 10:
               this.maxspeed = this.speed = 4.4;
               break;
            case 11:
               this.maxspeed = this.speed = 2.8;
               break;
            case 12:
               this.maxspeed = this.speed = 4;
               break;
            case 13:
               this.maxspeed = this.speed = 2;
               break;
            case 14:
               this.maxspeed = this.speed = 0.5;
         }
         this.maxspeed += this.game.globSpeedMod;
         this.speed = this.maxspeed;
         if(!this.destIndex)
         {
            if(this.track.verified)
            {
               x = this.track.nodes[this.destIndex].x + Helpers.randomRange(-10,10);
               y = this.track.nodes[this.destIndex].y + Helpers.randomRange(-10,10);
               this.getNextNode();
            }
            else
            {
               this.RemoveMe(false);
            }
         }
         else
         {
            this.getNextNode();
         }
      }
      
      internal function getNextNode() : *
      {
         var _loc4_:Number = NaN;
         if(this.destIndex == this.track.nodes.length)
         {
            this.GotToEnd();
            return;
         }
         this.destNode = this.track.nodes[this.destIndex];
         if(this.destNode == null)
         {
            return;
         }
         var _loc1_:Number = this.destNode.x - x;
         var _loc2_:Number = this.destNode.y - y;
         var _loc3_:Number = Math.sqrt(_loc1_ * _loc1_ + _loc2_ * _loc2_);
         this.vx = this.speed * _loc1_ / _loc3_;
         this.vy = this.speed * _loc2_ / _loc3_;
         if(this.rank > 12)
         {
            _loc4_ = Math.atan2(this.vx,-this.vy);
            if(this.destIndex > 1)
            {
               this.destAngle = _loc4_;
            }
            else
            {
               this.destAngle = angle = _loc4_;
            }
         }
      }
      
      public function Update() : *
      {
         var _loc1_:Bullet = null;
         var _loc2_:Number = NaN;
         var _loc3_:Tower = null;
         var _loc4_:* = undefined;
         var _loc5_:Number = NaN;
         var _loc6_:Number = NaN;
         var _loc7_:Number = NaN;
         var _loc8_:Number = NaN;
         var _loc9_:Boolean = false;
         var _loc10_:Number = NaN;
         var _loc11_:Number = NaN;
         var _loc12_:Number = NaN;
         var _loc13_:Point = null;
         var _loc14_:Point = null;
         if(Boolean(this.popped) || Boolean(this.done))
         {
            return;
         }
         if(this.rank > 12)
         {
            if(angle > Math.PI)
            {
               angle -= 2 * Math.PI;
            }
            else if(angle <= -Math.PI)
            {
               angle += 2 * Math.PI;
            }
            _loc2_ = this.destAngle - angle;
            if(_loc2_ > Math.PI)
            {
               _loc2_ -= 2 * Math.PI;
            }
            else if(-_loc2_ > Math.PI)
            {
               _loc2_ += 2 * Math.PI;
            }
            if(_loc2_ > this.rotSpeed)
            {
               angle += this.rotSpeed;
            }
            else if(-_loc2_ > this.rotSpeed)
            {
               angle -= this.rotSpeed;
            }
            else
            {
               angle = this.destAngle;
            }
         }
         else if(this.rank != 7 && this.rank != 9)
         {
            for each(_loc3_ in this.game.towerlist)
            {
               if(_loc3_.type == "ice" && _loc3_.upgradeNum == 4)
               {
                  _loc4_ = (_loc3_.x - x) * (_loc3_.x - x) + (_loc3_.y - y) * (_loc3_.y - y);
                  if(_loc4_ < _loc3_.arsq)
                  {
                     if(!this.arctic)
                     {
                        this.arctic = true;
                        break;
                     }
                  }
                  else
                  {
                     this.arctic = false;
                  }
               }
            }
         }
         if(this.glued)
         {
            ++this.timeGlued;
            if(this.game.ff)
            {
               ++this.timeGlued;
            }
            if(this.gluer)
            {
               if(this.timeGlued > this.gluer.glueLen || this.timeGlued > 1000)
               {
                  this.endGlue();
               }
               if(this.gluer.upgradeNum > 2)
               {
                  if(this.timeGlued > 0 && this.timeGlued % 80 == 0)
                  {
                     this.Pop("na",this.gluer);
                     return;
                  }
               }
            }
            else if(this.timeGlued > 1000)
            {
               this.endGlue();
            }
         }
         if(this.frozen)
         {
            ++this.timeFrozen;
            if(this.game.ff)
            {
               ++this.timeFrozen;
            }
            if(this.timeFrozen > this.freezer.freezeLen || this.timeFrozen > 100)
            {
               this.endFreeze();
            }
         }
         else
         {
            if((x - this.destNode.x) * (x - this.destNode.x) + (y - this.destNode.y) * (y - this.destNode.y) < 400)
            {
               ++this.destIndex;
               this.timeSinceLastWaypoint = 0;
               this.getNextNode();
            }
            else if(this.timeSinceLastWaypoint > 1500)
            {
               this.RemoveMe(false);
            }
            _loc5_ = this.vx;
            _loc6_ = this.vy;
            if(Boolean(this.glued) && this.rank != 12)
            {
               _loc5_ /= 3;
               _loc6_ /= 3;
            }
            if(Boolean(this.chilled) && this.rank != 7 && this.rank != 9)
            {
               _loc5_ /= 2;
               _loc6_ /= 2;
            }
            if(this.arctic)
            {
               _loc5_ /= 3;
               _loc6_ /= 3;
            }
            if(this.game.ff)
            {
               _loc5_ *= 2;
               _loc6_ *= 2;
            }
            x += _loc5_;
            y += _loc6_;
            this.prog += Math.abs(_loc5_);
            this.prog += Math.abs(_loc6_);
         }
         if(!this.chilled && !this.frozen && !this.glued && !this.arctic)
         {
            ++this.timeSinceLastWaypoint;
         }
         for each(_loc1_ in this.game.bulletlist)
         {
            if(Boolean(this.popped) || Boolean(this.done))
            {
               break;
            }
            if(this.parentBloon)
            {
               if(_loc1_ == this.parentBloon.popperBullet)
               {
                  if(!this.parentBloon.bloonBusted)
                  {
                     continue;
                  }
               }
            }
            if(_loc1_.type == "frag" && _loc1_.timealive < 4)
            {
               continue;
            }
            if(_loc1_.type == "gluetower" && Boolean(this.glued))
            {
               continue;
            }
            if(_loc1_.type == "pineapple")
            {
               if(!_loc1_.exploded)
               {
                  continue;
               }
            }
            if(_loc1_.type != "boomerang")
            {
               _loc11_ = _loc1_.x - x;
               if(_loc11_ < 0)
               {
                  _loc11_ = -_loc11_;
               }
               if(_loc11_ > 100)
               {
                  continue;
               }
               _loc12_ = _loc1_.y - y;
               if(_loc12_ < 0)
               {
                  _loc12_ = -_loc12_;
               }
               if(_loc12_ > 100)
               {
                  continue;
               }
            }
            _loc7_ = _loc1_.x;
            _loc8_ = _loc1_.y;
            _loc9_ = false;
            _loc10_ = _loc1_.hitRadius * _loc1_.hitRadius;
            if(_loc1_.type == "boomerang")
            {
               _loc13_ = new Point(_loc1_.inner.x,_loc1_.inner.y);
               _loc14_ = _loc1_.inner.localToGlobal(_loc13_);
               _loc7_ = _loc14_.x / 2 + _loc1_.x / 2;
               _loc8_ = _loc14_.y / 2 + _loc1_.y / 2;
            }
            if(_loc1_.hitRadius == -1)
            {
               continue;
            }
            if((_loc7_ - x) * (_loc7_ - x) + (_loc8_ - y) * (_loc8_ - y) < (_loc1_.hitRadius + this.radius) * (_loc1_.hitRadius + this.radius))
            {
               _loc9_ = true;
            }
            if(_loc9_)
            {
               if(_loc1_.type == "glue")
               {
                  if(this.rank < 13)
                  {
                     if(_loc1_.pierceCount == 0)
                     {
                        this.game.soundeffects.splat.play();
                     }
                     if(!this.glued)
                     {
                        ++_loc1_.pierceCount;
                     }
                     if(_loc1_.pierceCount >= _loc1_.pierceMax)
                     {
                        _loc1_.DeleteMe();
                     }
                     this.glueMe(_loc1_);
                  }
               }
               else
               {
                  if(this.rank == 8 && !_loc1_.leadbreak && _loc1_.type != "ice")
                  {
                     _loc1_.pierceCount += 5;
                     this.game.soundeffects.metalclink.play();
                     if(_loc1_.pierceCount >= _loc1_.pierceMax)
                     {
                        _loc1_.DeleteMe();
                     }
                     return;
                  }
                  ++_loc1_.pierceCount;
                  if(_loc1_.pierceCount >= _loc1_.pierceMax)
                  {
                     _loc1_.DeleteMe();
                  }
                  else
                  {
                     if(_loc1_.type == "spikes")
                     {
                        _loc1_.gotoAndStop(11 - (_loc1_.pierceMax - _loc1_.pierceCount));
                     }
                     if(_loc1_.type == "spikefactory")
                     {
                        _loc1_.nextFrame();
                     }
                  }
                  if((_loc1_.type == "bomb" || _loc1_.type == "fireball" || _loc1_.type == "gluetower" && _loc1_.shooter.upgradeNum > 3) && !_loc1_.hashit)
                  {
                     _loc1_.hashit = true;
                     _loc1_.vx = _loc1_.vy = 0;
                     _loc1_.gotoAndPlay(2);
                     if(_loc1_.type == "bomb" && this.game.premiumItems["fragbombs"] == 1)
                     {
                        this.game.fragBurst(_loc1_.shooter);
                     }
                  }
                  else if(_loc1_.type == "gluetower")
                  {
                     if(!this.glued)
                     {
                        this.glueMe(_loc1_);
                     }
                  }
                  else if(_loc1_.type == "ice")
                  {
                     if(!this.frozen && this.rank != 7 && this.rank != 9)
                     {
                        this.freezeMe(true,_loc1_);
                     }
                  }
                  else if(_loc1_.type == "tornado" || _loc1_.type == "tempest")
                  {
                     if(_loc1_ == this.blower)
                     {
                        --_loc1_.pierceCount;
                        continue;
                     }
                     if(this.rank < 13 && this.rank != 8)
                     {
                        this.destIndex = Helpers.random(this.destIndex);
                        this.getNextNode();
                        this.blower = _loc1_;
                        this.endFreeze();
                        this.endGlue();
                     }
                     if(_loc1_.shooter.upgradeNum > 3)
                     {
                        this.popperBullet = _loc1_;
                        this.Pop(_loc1_.type,_loc1_.shooter);
                     }
                  }
                  else if(!this.frozen)
                  {
                     this.popperBullet = _loc1_;
                     this.Pop(_loc1_.type,_loc1_.shooter);
                  }
                  else if(_loc1_.icebreak)
                  {
                     this.popperBullet = _loc1_;
                     this.Pop(_loc1_.type,_loc1_.shooter);
                  }
                  else if(_loc1_.type != "ice")
                  {
                     this.game.soundeffects.clink.play();
                  }
                  if(this.rank < 13)
                  {
                     return;
                  }
               }
            }
         }
      }
      
      public function endGlue() : *
      {
         this.glued = false;
         if(this.rank == 12)
         {
            this.glue.gotoAndStop(1);
         }
         else if(this.frozen)
         {
            gotoAndStopLabel("freeze");
         }
         else
         {
            gotoAndStop(1);
         }
      }
      
      public function endFreeze() : *
      {
         this.frozen = false;
         if(this.rank == 12)
         {
            this.freeze.gotoAndStop(1);
         }
         else if(this.glued)
         {
            gotoAndStopLabel("glue");
         }
         else
         {
            gotoAndStop(1);
         }
      }
      
      public function glueMe(param1:Bullet = null, param2:Bloon = null) : *
      {
         if(this.rank > 12 || Boolean(this.glued))
         {
            return;
         }
         if(this.rank == 12)
         {
            this.glue.gotoAndStopLabel("drawOn");
         }
         else if(this.frozen)
         {
            gotoAndStopLabel("gluefreeze");
         }
         else
         {
            gotoAndStopLabel("glue");
         }
         this.timeGlued = 0;
         this.glued = true;
         if(param1 != null)
         {
            this.gluer = param1.shooter;
            if(this.gluer == null)
            {
            }
         }
         if(param2 != null)
         {
            this.gluer = param2.gluer;
         }
      }
      
      public function freezeMe(param1:Boolean, param2:Bullet = null, param3:Bloon = null) : *
      {
         if(this.rank > 12)
         {
            return;
         }
         if(this.rank == 12)
         {
            this.freeze.gotoAndPlayLabel("drawOn");
         }
         else if(this.glued)
         {
            gotoAndStopLabel("gluefreeze");
         }
         else
         {
            gotoAndStopLabel("freeze");
         }
         this.frozen = true;
         this.timeFrozen = 0;
         if(param2 != null)
         {
            this.freezer = param2.shooter;
            if(this.freezer == null)
            {
            }
         }
         if(param3 != null)
         {
            this.freezer = param3.freezer;
         }
         if(this.freezer.upgradeNum > 1)
         {
            if(this.rank < 13)
            {
               this.chilled = true;
            }
         }
         if(param1)
         {
            if(this.freezer.upgradeNum > 2)
            {
               this.snapfrozen = true;
               this.Pop(param2.type,param2.shooter);
            }
         }
      }
      
      internal function GotToEnd() : *
      {
         this.game.Escaped(this);
         this.RemoveMe(false);
         this.done = true;
      }
      
      public function RemoveMe(param1:Boolean) : *
      {
         var _loc2_:Bloon = null;
         var _loc3_:Number = NaN;
         var _loc4_:Number = NaN;
         if(param1)
         {
            this.game.PoppedOne(false);
            if(this.rank > 1 && this.respawnMe)
            {
               _loc2_ = this;
               if(this.rank < 6)
               {
                  this.game.NewBloon(this.rank - 1,x,y,this);
               }
               else
               {
                  _loc3_ = this.vx / this.speed;
                  _loc4_ = this.vy / this.speed;
                  switch(this.rank)
                  {
                     case 6:
                     case 7:
                        this.game.NewBloon(5,x + _loc3_ * 15,y + _loc4_ * 15,_loc2_);
                        this.game.NewBloon(5,x - _loc3_ * 15,y - _loc4_ * 15,_loc2_);
                        break;
                     case 8:
                        this.game.NewBloon(6,x + _loc3_ * 10,y + _loc4_ * 10,_loc2_);
                        this.game.NewBloon(6,x - _loc3_ * 10,y - _loc4_ * 10,_loc2_);
                        break;
                     case 9:
                        this.game.NewBloon(6,x + _loc3_ * 10,y + _loc4_ * 10,_loc2_);
                        this.game.NewBloon(7,x - _loc3_ * 10,y - _loc4_ * 10,_loc2_);
                        break;
                     case 10:
                        this.game.NewBloon(9,x + _loc3_ * 15,y + _loc4_ * 15,_loc2_);
                        this.game.NewBloon(9,x - _loc3_ * 15,y - _loc4_ * 15,_loc2_);
                        break;
                     case 11:
                        this.game.NewBloon(5,x + _loc3_ * 15,y + _loc4_ * 15,_loc2_);
                        this.game.NewBloon(5,x - _loc3_ * 15,y - _loc4_ * 15,_loc2_);
                        break;
                     case 12:
                        this.game.NewBloon(10,x + _loc3_ * 20,y + _loc4_ * 20,_loc2_);
                        this.game.NewBloon(10,x - _loc3_ * 20,y - _loc4_ * 20,_loc2_);
                        break;
                     case 13:
                        this.game.NewBloon(12,x + _loc3_ * 40,y + _loc4_ * 40,_loc2_);
                        this.game.NewBloon(12,x - _loc3_ * 40,y - _loc4_ * 40,_loc2_);
                        this.game.NewBloon(12,x + _loc3_ * 20,y + _loc4_ * 20,_loc2_);
                        this.game.NewBloon(12,x - _loc3_ * 20,y - _loc4_ * 20,_loc2_);
                        break;
                     case 14:
                        this.game.NewBloon(13,x + _loc3_ * 60,y + _loc4_ * 60,_loc2_);
                        this.game.NewBloon(13,x - _loc3_ * 60,y - _loc4_ * 60,_loc2_);
                        this.game.NewBloon(13,x + _loc3_ * 20,y + _loc4_ * 20,_loc2_);
                        this.game.NewBloon(13,x - _loc3_ * 20,y - _loc4_ * 20,_loc2_);
                  }
               }
            }
         }
         deleteMe = true;
      }
      
      internal function Pop(param1:String, param2:Tower = null, param3:Boolean = true) : *
      {
         this.done = true;
         this.respawnMe = param3;
         if(param1 == "spikes" || param1 == "spikefactory" || param1 == "spikestorm")
         {
            this.popperBullet = null;
         }
         if(param1 == "mortar" && param2.upgradeNum > 2)
         {
            if(this.parentBloon)
            {
               if(!this.parentBloon.bloonBusted)
               {
                  this.bloonBusted = true;
               }
            }
            else
            {
               this.bloonBusted = true;
            }
         }
         this.popped = true;
         if((param1 == "bomb" || param1 == "pineapple" || param1 == "mortar") && this.rank < 12)
         {
            if(this.rank == 6 || this.rank == 9)
            {
               this.popped = false;
               this.done = false;
               return;
            }
            if(param2 != null)
            {
               ++param2.popcount;
            }
            this.blewup = true;
            this.RemoveMe(true);
         }
         else
         {
            if(param2 != null)
            {
               ++param2.popcount;
            }
            this.popped = true;
            if(this.rank == 12)
            {
               this.parentBloon = this;
               ++this.hits;
               if(this.hits <= 8)
               {
                  this.game.ceramicSnd.play(0,1);
                  this.popped = false;
                  this.done = false;
                  if(param2)
                  {
                     --param2.popcount;
                  }
                  gotoAndStop(this.hits + 2);
               }
               else
               {
                  this.RemoveMe(true);
               }
               return;
            }
            if(this.rank == 13)
            {
               ++this.hits;
               this.parentBloon = this;
               if(param2)
               {
                  if(param1 == "bomb" && param2.upgradeNum == 4)
                  {
                     this.hits += 10;
                  }
               }
               if(this.hits < 200)
               {
                  this.popped = false;
                  this.done = false;
                  if(param2)
                  {
                     --param2.popcount;
                  }
                  this.game.zeppHit.play();
               }
               else
               {
                  this.game.zeppSmash.play();
                  this.RemoveMe(true);
               }
               return;
            }
            if(this.rank == 14)
            {
               this.parentBloon = this;
               ++this.hits;
               if(param1 == "bomb" && param2.upgradeNum == 4)
               {
                  this.hits += 10;
               }
               if(this.hits < 700)
               {
                  if(param2)
                  {
                     --param2.popcount;
                  }
                  this.popped = false;
                  this.done = false;
                  this.game.zeppHit.play();
               }
               else
               {
                  this.game.zeppSmash.play();
                  this.RemoveMe(true);
               }
               return;
            }
            ++this.game.poppedThisFrame;
            if(this.game.poppedThisFrame > 2)
            {
               this.RemoveMe(true);
            }
            else
            {
               this.game["pop" + Helpers.random(4) + "Snd"].play();
               gotoAndPlayLabel("pop");
            }
         }
      }
      
      public function playZepSmash() : *
      {
         this.game.zeppSmash.play(0,1);
      }
   }
}

