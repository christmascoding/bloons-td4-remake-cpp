package
{
   import flash.events.*;
   import flash.utils.*;
   
   public class Helpers
   {
      
      public function Helpers()
      {
         super();
      }
      
      public static function random(param1:int) : *
      {
         return int(Math.ceil(Math.random() * param1));
      }
      
      public static function randomRange(param1:int, param2:int) : *
      {
         var _loc3_:int = Math.round(Math.random() * param2);
         return _loc3_ + param1;
      }
      
      public static function skewedRandom(param1:int) : *
      {
         var _loc2_:* = random(Math.floor(param1 / 2));
         var _loc3_:* = random(Math.floor(param1 / 2));
         var _loc4_:* = random(param1);
         var _loc5_:* = _loc2_ + _loc3_;
         if(_loc5_ == 2 && _loc4_ == 1)
         {
            return 1;
         }
         if(_loc5_ > _loc4_)
         {
            return _loc5_;
         }
         return _loc4_;
      }
      
      public static function waitForSomething(param1:int, param2:Function) : *
      {
         var endTimer:* = undefined;
         var ptime:int = param1;
         var callBack:Function = param2;
         endTimer = function(param1:TimerEvent):*
         {
            callBack();
         };
         var doTimer:Timer = new Timer(ptime,1);
         doTimer.addEventListener(TimerEvent.TIMER,endTimer);
         doTimer.start();
      }
      
      public static function getDistSq(param1:Number, param2:Number, param3:Number, param4:Number) : *
      {
         return (param1 - param3) * (param1 - param3) + (param2 - param4) * (param2 - param4);
      }
   }
}

