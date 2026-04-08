package bitClip
{
   import flash.display.Bitmap;
   import flash.display.MovieClip;
   import flash.geom.Rectangle;
   
   public class BitClipPlus extends BitClip
   {
      
      public var children:Array = [];
      
      public function BitClipPlus(param1:MovieClip = null, param2:uint = 0)
      {
         super(param1,param2);
      }
      
      public function addChild(param1:BitClip) : *
      {
         this.children.push(param1);
      }
      
      public function removeChild(param1:BitClip) : void
      {
         this.children.splice(this.children.indexOf(param1),1);
      }
      
      override public function render(param1:Bitmap, param2:Rectangle, param3:Number = 0, param4:Number = 0, param5:Number = 0) : *
      {
         var _loc6_:BitClip = null;
         super.render(param1,param2);
         if(this.children.length > 0)
         {
            for each(_loc6_ in this.children)
            {
               _loc6_.render(param1,param2,this.x,this.y,this.angle);
            }
         }
      }
   }
}

