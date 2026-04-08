package bitClip
{
   import flash.display.Bitmap;
   import flash.display.MovieClip;
   import flash.geom.*;
   import flash.utils.*;
   
   public class BitClip
   {
      
      private static var animations:Dictionary;
      
      public var x:Number = 0;
      
      public var y:Number = 0;
      
      public var angle:Number = 0;
      
      public var currentFrame:uint;
      
      public var totalFrames:uint;
      
      public var playing:Boolean = true;
      
      private var frameAction:Function;
      
      private var didGotoAction:Boolean;
      
      public var deleteMe:Boolean = false;
      
      public var clip:MovieClip;
      
      protected var animation:Animation;
      
      private var rotationStepsNum:uint;
      
      public function BitClip(param1:MovieClip = null, param2:uint = 0)
      {
         var _loc3_:Animation = null;
         super();
         if(param1 != null)
         {
            if(this.clip == null)
            {
               this.clip = param1;
            }
         }
         if(param2 != 0)
         {
            this.rotationStepsNum = param2;
         }
         if(animations == null)
         {
            animations = new Dictionary();
         }
         if(this.clip != null)
         {
            this.totalFrames = this.clip.totalFrames;
            this.currentFrame = 1;
            _loc3_ = animations[this.clip] as Animation;
            if(_loc3_)
            {
               this.animation = _loc3_;
            }
            else
            {
               this.setSource();
            }
         }
      }
      
      public static function shushLoad(param1:Function, param2:Function, ... rest) : void
      {
         var _loc4_:Class = null;
         var _loc5_:BitClip = null;
         Animation.shushLoadEnqueueFunction = param1;
         Animation.shushLoadQueueHurry = param2;
         Animation.shushLoad = true;
         for each(_loc4_ in rest)
         {
            _loc5_ = new _loc4_();
         }
         Animation.shushLoad = false;
      }
      
      protected function set rotateSteps(param1:uint) : *
      {
         if(this.clip == null)
         {
            this.rotationStepsNum = param1;
         }
      }
      
      protected function set definitionClip(param1:MovieClip) : *
      {
         if(this.clip == null)
         {
            this.clip = param1;
         }
      }
      
      private function setSource() : *
      {
         var _loc1_:Animation = new Animation(this.clip,this.rotationStepsNum);
         animations[this.clip] = _loc1_;
         this.animation = _loc1_;
      }
      
      public function render(param1:Bitmap, param2:Rectangle, param3:Number = 0, param4:Number = 0, param5:Number = 0) : *
      {
         while(!this.animation.loaded)
         {
            Animation.shushLoadQueueHurry();
         }
         var _loc6_:PositionedBMD = this.animation.getBMD(this.currentFrame,this.angle + param5);
         var _loc7_:Point = _loc6_.pos.subtract(param2.topLeft);
         _loc7_.offset(this.x,this.y);
         _loc7_.offset(param3,param4);
         param1.bitmapData.copyPixels(_loc6_.data,_loc6_.data.rect,_loc7_,null,null,true);
         if(this.playing)
         {
            this.didGotoAction = false;
            if(this.animation.actions != null)
            {
               if(this.animation.actions[this.currentFrame])
               {
                  this.frameAction = this.animation.actions[this.currentFrame];
                  this.frameAction(this);
               }
            }
            if(this.playing && !this.didGotoAction)
            {
               ++this.currentFrame;
               if(this.currentFrame > this.totalFrames)
               {
                  this.currentFrame = 1;
               }
            }
         }
      }
      
      public function get bmd() : PositionedBMD
      {
         var _loc1_:PositionedBMD = this.animation.getBMD(this.currentFrame,this.angle);
         var _loc2_:PositionedBMD = new PositionedBMD();
         _loc2_.data = _loc1_.data;
         _loc2_.pos = _loc1_.pos.clone();
         _loc2_.pos.offset(this.x,this.y);
         return _loc2_;
      }
      
      public function setFrameAction(param1:uint, param2:Function) : *
      {
         if(!this.animation.actions)
         {
            this.animation.actions = [];
         }
         if(!this.animation.actions[param1])
         {
            this.animation.actions[param1] = param2;
         }
      }
      
      public function play() : *
      {
         this.playing = true;
      }
      
      public function stop() : *
      {
         this.playing = false;
      }
      
      public function gotoAndPlay(param1:int) : *
      {
         if(param1 > 0 && param1 <= this.totalFrames)
         {
            this.currentFrame = param1;
         }
         this.playing = true;
         this.didGotoAction = true;
      }
      
      public function gotoAndStop(param1:int) : *
      {
         if(param1 > 0 && param1 <= this.totalFrames)
         {
            this.currentFrame = param1;
         }
         this.playing = false;
         this.didGotoAction = true;
      }
      
      public function gotoAndStopLabel(param1:String) : *
      {
         if(this.animation.labels[param1] != null)
         {
            this.currentFrame = this.animation.labels[param1];
         }
         this.playing = false;
         this.didGotoAction = true;
      }
      
      public function gotoAndPlayLabel(param1:String) : *
      {
         if(this.animation.labels[param1] != null)
         {
            this.currentFrame = this.animation.labels[param1];
         }
         this.playing = true;
         this.didGotoAction = true;
      }
      
      public function get recto() : Rectangle
      {
         var _loc1_:PositionedBMD = this.bmd;
         return new Rectangle(_loc1_.pos.x,_loc1_.pos.y,_loc1_.data.width,_loc1_.data.height);
      }
      
      public function step() : *
      {
         if(this.playing)
         {
            ++this.currentFrame;
            if(this.currentFrame > this.totalFrames)
            {
               this.currentFrame = 1;
            }
         }
      }
   }
}

