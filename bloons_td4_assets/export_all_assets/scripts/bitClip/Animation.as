package bitClip
{
   import flash.display.*;
   import flash.geom.*;
   import flash.utils.*;
   
   public class Animation
   {
      
      private static var _shushLoadEnqueue:Function;
      
      private static var _shushLoadHurry:Function;
      
      private static var _shushLoaded:Function;
      
      private static const TWOPI:Number = Math.PI * 2;
      
      private static const ROTATION_STEPS_DEFAULT:uint = 1;
      
      private static var _shushLoad:Boolean = false;
      
      private var _rotationStepsNum:uint;
      
      private var _rotationStepSize:Number;
      
      private var _loaded:Boolean = true;
      
      private var frames:Array;
      
      public var labels:Dictionary;
      
      public var actions:Array;
      
      private var rotIndex:uint;
      
      public function Animation(param1:MovieClip, param2:uint = 0)
      {
         var _loc3_:PositionedBMD = null;
         var _loc4_:Number = NaN;
         var _loc5_:Rectangle = null;
         var _loc8_:Array = null;
         var _loc10_:FrameLabel = null;
         var _loc12_:uint = 0;
         super();
         if(param2 == 0)
         {
            this._rotationStepsNum = ROTATION_STEPS_DEFAULT;
         }
         else
         {
            this._rotationStepsNum = param2;
         }
         this._rotationStepSize = TWOPI / this._rotationStepsNum;
         this.frames = new Array(param1.totalFrames);
         this.labels = new Dictionary();
         var _loc6_:Matrix = new Matrix();
         var _loc7_:MovieClip = new MovieClip();
         var _loc9_:uint = 0;
         while(_loc9_ < param1.totalFrames)
         {
            _loc8_ = new Array(this._rotationStepsNum);
            this.frames[_loc9_] = _loc8_;
            param1.gotoAndStop(_loc9_ + 1);
            _loc12_ = 0;
            while(_loc12_ < this._rotationStepsNum)
            {
               _loc3_ = new PositionedBMD();
               _loc8_[_loc12_] = _loc3_;
               _loc4_ = _loc12_ * this._rotationStepSize;
               param1.rotation = _loc4_ * 360 / TWOPI;
               _loc5_ = param1.getBounds(_loc7_);
               _loc6_.identity();
               _loc6_.rotate(_loc4_);
               _loc6_.translate(-_loc5_.x,-_loc5_.y);
               _loc3_.pos = _loc5_.topLeft;
               _loc3_.data = new BitmapData(_loc5_.width,_loc5_.height,true,0);
               _loc3_.data.draw(param1,_loc6_);
               _loc12_++;
            }
            _loc9_++;
         }
         var _loc11_:uint = 0;
         while(_loc11_ < param1.currentLabels.length)
         {
            _loc10_ = param1.currentLabels[_loc11_];
            this.labels[_loc10_.name] = _loc10_.frame;
            _loc11_++;
         }
      }
      
      public static function set shushLoad(param1:Boolean) : void
      {
         _shushLoad = param1;
      }
      
      public static function set shushLoadEnqueueFunction(param1:Function) : void
      {
         _shushLoadEnqueue = param1;
      }
      
      public static function set shushLoadQueueHurry(param1:Function) : void
      {
         _shushLoadHurry = param1;
      }
      
      public static function get shushLoadQueueHurry() : Function
      {
         return _shushLoadHurry;
      }
      
      public static function set isShushLoaded(param1:Function) : void
      {
         _shushLoaded = param1;
      }
      
      public static function get isShushLoaded() : Function
      {
         return _shushLoaded;
      }
      
      public function getBMD(param1:uint, param2:Number = 0) : PositionedBMD
      {
         while(param2 < 0)
         {
            param2 += TWOPI;
         }
         while(param2 >= TWOPI)
         {
            param2 -= TWOPI;
         }
         this.rotIndex = param2 / this._rotationStepSize + 0.5;
         if(this.rotIndex == this._rotationStepsNum)
         {
            this.rotIndex = 0;
         }
         return this.frames[param1 - 1][this.rotIndex];
      }
      
      public function get loaded() : Boolean
      {
         return this._loaded;
      }
      
      private function setLoaded() : void
      {
         this._loaded = true;
      }
   }
}

